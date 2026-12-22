#pragma once
namespace srv {
// A future backend must be prepared outside process(), owned by the caller,
// and remain alive until audio processing has stopped. These interfaces are
// deliberately zero-additional-latency only for v0.4's fixed PDC contract.
// No file IO, allocation, or locking is allowed in tick(). Stereo state is
// owned by the backend and indexed by channel. No actual file loader yet.
struct ExternalAmp {
    virtual ~ExternalAmp()=default;
    virtual float tick(float input,int channel) noexcept=0;
    virtual bool includesCabinet() const noexcept=0;
};
struct ExternalCabinet {
    virtual ~ExternalCabinet()=default;
    virtual float tick(float input,int channel) noexcept=0;
};
struct ExternalLane {
    ExternalAmp* amp=nullptr;
    ExternalCabinet* cabinet=nullptr;
    ExternalCabinet* cabinetB=nullptr;
};
}
