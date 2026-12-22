"""Generate a temporary numeric fixture from a user's own modern NAM/PCM WAV.
Requires NumPy. No capture/IR is redistributed. Run test_v06 with the resulting file.
The vectorized reference uses causal convolution directly (not the C++ ring DSP).
"""
import argparse,json,wave
import numpy as np
p=argparse.ArgumentParser();p.add_argument("nam");p.add_argument("wav");p.add_argument("fixture");a=p.parse_args()
root=json.load(open(a.nam,encoding="utf-8"))
sub=root["config"]["submodels"] if root["architecture"]=="SlimmableContainer" else [{"model":root}]
with open(a.fixture,"w") as f:
    print(len(sub),file=f)
    for m in sub:
        m=m["model"];c=m["config"]["layers"][0];n=c["channels"];ds=c["dilations"];ks=c["kernel_sizes"];hk=c["head"]["kernel_size"]
        slopes=[x["negative_slope"] for x in c["activation"]];w=np.array(m["weights"],dtype=np.float64);idx=0
        def take(shape):
            global idx
            size=int(np.prod(shape));v=w[idx:idx+size].reshape(shape);idx+=size;return v
        warm=1+sum(d*(k-1) for d,k in zip(ds,ks))+hk-1
        t=np.arange(1536);raw=.13*np.sin(t*.031)+.04*np.sin(t*.113);raw[512:768]*=2.3
        signal=np.r_[np.zeros(warm),raw];x=signal[:,None]*take((n,))[None,:];h=np.zeros_like(x)
        for d,k,s in zip(ds,ks,slopes):
            weights=take((n,n,k));bias=take((n,));condition=take((n,))
            z=np.broadcast_to(bias,x.shape).copy()+signal[:,None]*condition
            for j in range(k):
                off=(k-1-j)*d
                if off:z[off:]+=x[:-off]@weights[:,:,j].T
                else:z+=x@weights[:,:,j].T
            z=np.where(z>=0,z,s*z);h+=z
            x+=z@take((n,n)).T+take((n,))
        hw=take((n,hk));hb=take((1,));out=np.full(len(signal),hb[0])
        for j in range(hk):
            off=hk-1-j
            if off:out[off:]+=h[:-off]@hw[:,j]
            else:out+=h@hw[:,j]
        out*=take((1,))[0];assert idx==len(w)
        print(n,hk,len(ds),len(w),len(raw),file=f)
        for d,k,s in zip(ds,ks,slopes):print(d,k,s,file=f)
        np.savetxt(f,w[None,:],fmt="%.12g")
        np.savetxt(f,np.column_stack([raw,out[warm:]]),fmt="%.12g")
    with wave.open(a.wav,"rb") as audio:
        assert audio.getnchannels()==1 and audio.getframerate()==48000 and audio.getsampwidth()==3
        v=np.frombuffer(audio.readframes(audio.getnframes()),dtype=np.uint8).reshape(-1,3).astype(np.int32)
        q=v[:,0] | (v[:,1]<<8) | (v[:,2]<<16);q=np.where(q>=2**23,q-2**24,q)/(2**23)
    print(len(q),file=f);np.savetxt(f,q,fmt="%.12g")
