"""Local, offline paired reference preparation. Never uploads audio.
Requires Python 3 and NumPy. WAV mode accepts matched PCM mono WAV files;
NAM mode supports the previously validated SlimmableContainer WaveNet layout.
"""
import argparse,json,wave
import numpy as np

def pcm(path):
    with wave.open(path,"rb") as f:
        if f.getnchannels()!=1 or f.getsampwidth() not in (2,3,4) or f.getcomptype()!="NONE":
            raise ValueError("Use mono signed PCM WAV (16, 24, or 32 bit integer)")
        sr=f.getframerate(); w=f.getsampwidth(); raw=f.readframes(f.getnframes())
    if w==3:
        b=np.frombuffer(raw,dtype=np.uint8).reshape(-1,3).astype(np.int32)
        x=b[:,0]|(b[:,1]<<8)|(b[:,2]<<16)
        x=np.where(x>=2**23,x-2**24,x)/(2**23)
    else:x=np.frombuffer(raw,dtype="<i2" if w==2 else "<i4").astype(np.float64)/(2**(8*w-1))
    return sr,x

def render_nam(root,quality,signal):
    if root.get("architecture")!="SlimmableContainer":
        raise ValueError("This offline reference generator supports the validated SlimmableContainer layout only")
    subs=root["config"]["submodels"]
    if quality not in ("efficient","full"):raise ValueError("quality")
    # Preserve file order; select the fewest or most hidden channels.
    sub=sorted(subs,key=lambda s:s["model"]["config"]["layers"][0]["channels"])
    model=(sub[0] if quality=="efficient" else sub[-1])["model"]
    if model.get("architecture")!="WaveNet":raise ValueError("Expected WaveNet submodel")
    layers=model["config"]["layers"]
    if len(layers)!=1:raise ValueError("Only one validated layer array supported")
    c=layers[0];n=c["channels"];ds=c["dilations"];ks=c["kernel_sizes"];hk=c["head"]["kernel_size"]
    slopes=[x["negative_slope"] for x in c["activation"]]
    if not (len(ds)==len(ks)==len(slopes)):raise ValueError("Unsupported network")
    if c.get("gated",False) or c.get("groups_input",1)!=1 or c.get("groups_input_mixin",1)!=1:
        raise ValueError("Unsupported active features")
    if c.get("input_size")!=1 or c.get("condition_size")!=1 or c.get("bottleneck",n)!=n:
        raise ValueError("Unsupported channel topology")
    if model["config"].get("head") is not None or model["config"].get("condition_dsp") is not None:
        raise ValueError("Unsupported top level head/conditioning")
    if c["head"].get("out_channels")!=1 or not c["head"].get("bias"):
        raise ValueError("Expected mono biased head")
    if any(k!="none" for k in c.get("gating_mode",[])) or any(k is not None for k in c.get("secondary_activation",[])):
        raise ValueError("Unsupported gating/secondary activation")
    if any(c.get(k,{}).get("active",False) for k in ("head1x1","conv_pre_film","conv_post_film","input_mixin_pre_film","input_mixin_post_film","activation_pre_film","activation_post_film","layer1x1_post_film","head1x1_post_film")):
        raise ValueError("Unsupported modulation/projection")
    if not c.get("layer1x1",{}).get("active",True) or c.get("layer1x1",{}).get("groups",1)!=1:
        raise ValueError("Expected ungrouped active layer projection")
    if any(k.get("type")!="LeakyReLU" for k in c["activation"]):
        raise ValueError("Unsupported activation")
    weights=np.asarray(model["weights"],dtype=np.float64);idx=0
    def take(shape):
        nonlocal idx
        size=int(np.prod(shape));v=weights[idx:idx+size].reshape(shape);idx+=size;return v
    warm=1+sum(d*(k-1) for d,k in zip(ds,ks))+hk-1
    signal=np.r_[np.zeros(warm),signal]
    x=signal[:,None]*take((n,))[None,:];h=np.zeros_like(x)
    for d,k,slope in zip(ds,ks,slopes):
        w=take((n,n,k));b=take((n,));condition=take((n,))
        z=np.broadcast_to(b,x.shape).copy()+signal[:,None]*condition
        for j in range(k):
            off=(k-1-j)*d
            if off:z[off:]+=x[:-off]@w[:,:,j].T
            else:z+=x@w[:,:,j].T
        z=np.where(z>=0,z,slope*z);h+=z;x+=z@take((n,n)).T+take((n,))
    hw=take((n,hk));hb=take((1,));out=np.full(len(signal),hb[0])
    for j in range(hk):
        off=hk-1-j
        if off:out[off:]+=h[:-off]@hw[:,j]
        else:out+=h@hw[:,j]
    out*=take((1,))[0]
    if idx!=len(weights):raise ValueError("Unconsumed weights; unsupported capture")
    return out[warm:],n

def synthetic(sr):
    # 30 unique excitations: independent frequencies, levels, transient
    # envelopes, and occasional two-note intervals. No recorded song audio.
    parts=[]
    notes=[82.41,98,110,123.47,146.83,164.81,196,220,246.94,329.63]
    levels=[.035,.07,.14,.28,.12,.2,.045,.11,.24,.17]
    for i in range(30):
        t=np.arange(int(sr*.085))/sr
        f=notes[(i*7+i//10)%10];amp=levels[(i*3+2*(i//10))%10]
        x=amp*(np.sin(2*np.pi*f*t)+.35*np.sin(2*np.pi*2.03*f*t)+.18*np.sin(2*np.pi*4.07*f*t)+.11*np.sin(2*np.pi*7.13*f*t))
        if i%3==1:x+=amp*.40*np.sin(2*np.pi*f*1.5*t)
        if i%3==2:x*=.3+.7*np.exp(-t/.022)
        x*=np.minimum(1,t/.003)*np.minimum(1,(t[-1]-t)/.006)
        parts.append(x)
    return np.concatenate(parts)

p=argparse.ArgumentParser()
sub=p.add_subparsers(dest="mode",required=True)
a=sub.add_parser("wav");a.add_argument("di");a.add_argument("reference");a.add_argument("out");a.add_argument("--reference-delay",type=int,default=0,help="Reference lag in samples; positive means discard that many reference samples")
b=sub.add_parser("nam");b.add_argument("capture");b.add_argument("out");b.add_argument("--quality",choices=("efficient","full"),default="efficient")
args=p.parse_args()
if args.mode=="wav":
    sr,x=pcm(args.di);r,y=pcm(args.reference)
    if sr!=r:raise ValueError("Sample rates must match")
    lag=args.reference_delay
    if lag>0:y=y[lag:]
    elif lag<0:x=x[-lag:]
    n=min(len(x),len(y));x=x[:n];y=y[:n]
else:
    root=json.load(open(args.capture,encoding="utf-8"))
    sr=int(root.get("sample_rate",48000));x=synthetic(sr)
    y,n=render_nam(root,args.quality,x)
    print("Reference: supported WaveNet, hidden channels:",n,"capture metadata:",root.get("metadata",{}).get("gear_type","unspecified"))
if not 8000<=sr<=192000 or len(x)<sr*.765 or not np.isfinite(x).all() or not np.isfinite(y).all():raise ValueError("Need finite paired data >=0.765s at supported rate")
# Limit to 8 seconds to keep coordinate search bounded.
x=x[:sr*8];y=y[:len(x)]
np.savetxt(args.out,np.column_stack([x,y]),fmt="%.9g")
print("Rate",sr,"samples",len(x),"saved local paired text",args.out)
