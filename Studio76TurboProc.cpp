// Creado por Israel Torres
// El día 26/11/2026 20:08
// alientostd@gmail.com

#include "Studio76Turbo.h"

#include <cmath>

namespace alientos {

// Creado por Israel Torres
// El día 26/11/2026 20:08
// alientostd@gmail.com
static constexpr double kLog2Db = 8.6858896380650365530225783783321;

// Creado por Israel Torres
// El día 26/11/2026 20:08
// alientostd@gmail.com
static constexpr double kDb2Log = 0.11512925464970228420089957273422;

// Creado por Israel Torres
// El día 26/11/2026 20:08
// alientostd@gmail.com
static constexpr double kRatioAtTime = 0.00001;

// Creado por Israel Torres
// El día 26/11/2026 20:08
// alientostd@gmail.com
static constexpr double kRatioRelTime = 0.5;

// Creado por Israel Torres
// El día 26/11/2026 20:44
// alientostd@gmail.com
static constexpr double kSatDrivePerDb = 0.05;

// Creado por Israel Torres
// El día 26/11/2026 20:44
// alientostd@gmail.com
static constexpr double kSatDriveMax = 0.85;

// Creado por Israel Torres
// El día 26/11/2026 20:56
// alientostd@gmail.com
static constexpr double kSatLevelGain = 0.35;

// Creado por Israel Torres
// El día 26/11/2026 21:09
// alientostd@gmail.com
static constexpr double kSatCubic = 0.24;

// Creado por Israel Torres
// El día 26/11/2026 20:44
// alientostd@gmail.com
// Modificado por Israel Torres
// El día 26/11/2026 21:09
// alientostd@gmail.com
static double saturateSample(double sample, double drive, double k)
{
    if (drive <= 0.0001)
        return sample;

    const double s = (sample > 1.5) ? 1.5 : ((sample < -1.5) ? -1.5 : sample);
    double shaped = s * (1.0 - k * s * s);
    if (shaped > 1.0)
        shaped = 1.0;
    else if (shaped < -1.0)
        shaped = -1.0;
    return shaped;
}

// Creado por Israel Torres
// El día 26/11/2026 20:08
// alientostd@gmail.com
Studio76TurboDSP::Studio76TurboDSP()
    : sampleRate_(44100.0)
    , prepared_(false)
    , threshV_(1.0)
    , ratio_(4.0)
    , allIn_(false)
    , makeupV_(1.0)
    , atCoef_(0.0)
    , relCoef_(0.0)
    , ratAtCoef_(0.0)
    , ratRelCoef_(0.0)
    , mix_(1.0)
    , runDb_(0.0)
    , runRatio_(0.0)
    , aveRatio_(0.0)
    , levelEnv_(0.0)
    , levelCoef_(0.0)
    , satDrive_(0.0)
    , satCount_(0)
{
    params_[kThreshold] = 0.0;
    params_[kRatio] = 0.0;
    params_[kGain] = 0.0;
    params_[kAttack] = 20.0;
    params_[kRelease] = 250.0;
    params_[kMix] = 100.0;
    params_[kListen] = 0.0;

    updateDerived();
}

// Creado por Israel Torres
// El día 26/11/2026 20:08
// alientostd@gmail.com
Studio76TurboDSP::~Studio76TurboDSP()
{
    release();
}

// Creado por Israel Torres
// El día 26/11/2026 20:08
// alientostd@gmail.com
bool Studio76TurboDSP::prepare(double sampleRate)
{
    if (!(sampleRate > 0.0))
        return false;

    sampleRate_ = sampleRate;
    prepared_ = true;
    updateDerived();
    reset();
    return true;
}

// Creado por Israel Torres
// El día 26/11/2026 20:08
// alientostd@gmail.com
void Studio76TurboDSP::release()
{
    prepared_ = false;
    reset();
}

// Creado por Israel Torres
// El día 26/11/2026 20:08
// alientostd@gmail.com
void Studio76TurboDSP::reset()
{
    runDb_ = 0.0;
    runRatio_ = 0.0;
    aveRatio_ = 0.0;
    levelEnv_ = 0.0;
    satDrive_ = 0.0;
    satCount_ = 0;
}

// Creado por Israel Torres
// El día 26/11/2026 20:08
// alientostd@gmail.com
void Studio76TurboDSP::setParam(int index, double value)
{
    if (index < 0 || index >= kParamCount)
        return;

    if (!(value == value))
        return;

    switch (index)
    {
    case kThreshold:
        if (value < -60.0)
            value = -60.0;
        else if (value > 0.0)
            value = 0.0;
        break;
    case kRatio:
        value = std::floor(value + 0.5);
        if (value < 0.0)
            value = 0.0;
        else if (value > 4.0)
            value = 4.0;
        break;
    case kGain:
        if (value < -20.0)
            value = -20.0;
        else if (value > 24.0)
            value = 24.0;
        break;
    case kAttack:
        if (value < 20.0)
            value = 20.0;
        else if (value > 2000.0)
            value = 2000.0;
        break;
    case kRelease:
        if (value < 20.0)
            value = 20.0;
        else if (value > 1000.0)
            value = 1000.0;
        break;
    case kMix:
        if (value < 0.0)
            value = 0.0;
        else if (value > 100.0)
            value = 100.0;
        break;
    case kListen:
        value = (value >= 0.5) ? 1.0 : 0.0;
        break;
    default:
        return;
    }

    if (params_[index] == value)
        return;

    params_[index] = value;
    updateDerived();
}

// Creado por Israel Torres
// El día 26/11/2026 20:08
// alientostd@gmail.com
double Studio76TurboDSP::param(int index) const
{
    if (index < 0 || index >= kParamCount)
        return 0.0;
    return params_[index];
}

// Creado por Israel Torres
// El día 26/11/2026 20:08
// alientostd@gmail.com
bool Studio76TurboDSP::isPrepared() const
{
    return prepared_;
}

// Creado por Israel Torres
// El día 26/11/2026 20:08
// alientostd@gmail.com
double Studio76TurboDSP::sampleRate() const
{
    return sampleRate_;
}

// Creado por Israel Torres
// El día 26/11/2026 20:08
// alientostd@gmail.com
int Studio76TurboDSP::tailFrames() const
{
    return 0;
}

// Creado por Israel Torres
// El día 26/11/2026 20:08
// alientostd@gmail.com
void Studio76TurboDSP::updateDerived()
{
    threshV_ = std::exp(params_[kThreshold] * kDb2Log);

    const int rpos = static_cast<int>(params_[kRatio] + 0.5);
    if (rpos <= 0)
    {
        ratio_ = 4.0;
        allIn_ = false;
    }
    else if (rpos == 1)
    {
        ratio_ = 8.0;
        allIn_ = false;
    }
    else if (rpos == 2)
    {
        ratio_ = 12.0;
        allIn_ = false;
    }
    else if (rpos == 3)
    {
        ratio_ = 20.0;
        allIn_ = false;
    }
    else
    {
        ratio_ = 20.0;
        allIn_ = true;
    }

    makeupV_ = std::exp(params_[kGain] * kDb2Log);

    double attack = params_[kAttack] * 0.000001;
    if (attack < 0.000000001)
        attack = 0.000000001;

    double release = params_[kRelease] * 0.001;
    if (release < 0.000000001)
        release = 0.000000001;

    atCoef_ = std::exp(-1.0 / (attack * sampleRate_));
    relCoef_ = std::exp(-1.0 / (release * sampleRate_));
    ratAtCoef_ = std::exp(-1.0 / (kRatioAtTime * sampleRate_));
    ratRelCoef_ = std::exp(-1.0 / (kRatioRelTime * sampleRate_));
    mix_ = params_[kMix] / 100.0;

    levelCoef_ = 1.0 - std::exp(-16.0 / (0.01 * sampleRate_));
}

// Creado por Israel Torres
// El día 26/11/2026 20:08
// alientostd@gmail.com
// Modificado por Israel Torres
// El día 26/11/2026 20:32
// alientostd@gmail.com
void Studio76TurboDSP::process(const float* inL, const float* inR, const float* scL,
                               const float* scR, float* outL, float* outR, int frames)
{
    processTyped<float, float>(inL, inR, scL, scR, outL, outR, frames);
}

// Creado por Israel Torres
// El día 26/11/2026 20:08
// alientostd@gmail.com
// Modificado por Israel Torres
// El día 26/11/2026 20:32
// alientostd@gmail.com
void Studio76TurboDSP::process64(const double* inL, const double* inR, const double* scL,
                                 const double* scR, double* outL, double* outR, int frames)
{
    processTyped<double, double>(inL, inR, scL, scR, outL, outR, frames);
}

// Creado por Israel Torres
// El día 26/11/2026 20:08
// alientostd@gmail.com
// Modificado por Israel Torres
// El día 26/11/2026 20:32
// alientostd@gmail.com
template <typename TIn, typename TOut>
void Studio76TurboDSP::processTyped(const TIn* inL, const TIn* inR, const TIn* scL,
                                    const TIn* scR, TOut* outL, TOut* outR, int frames)
{
    const bool listen = params_[kListen] >= 0.5;

    for (int i = 0; i < frames; ++i)
    {
        const double inLeft = (inL != nullptr) ? static_cast<double>(inL[i]) : 0.0;
        const double inRight = (inR != nullptr) ? static_cast<double>(inR[i]) : inLeft;

        double detLeft = inLeft;
        double detRight = inRight;
        if (scL != nullptr)
        {
            detLeft = static_cast<double>(scL[i]);
            detRight = (scR != nullptr) ? static_cast<double>(scR[i]) : detLeft;
        }

        const double absLeft = std::fabs(detLeft);
        const double absRight = std::fabs(detRight);
        double maxspl = (absLeft > absRight) ? absLeft : absRight;
        maxspl = maxspl * maxspl;
        const double det = std::sqrt(maxspl > 0.0 ? maxspl : 0.0);

        double overdb = 0.0;
        if (threshV_ > 0.0 && det > 0.0)
        {
            const double lin = det / threshV_;
            if (lin > 0.0)
            {
                overdb = kLog2Db * std::log(lin);
                if (overdb < 0.0)
                    overdb = 0.0;
            }
        }

        if (overdb - runDb_ > 5.0)
            aveRatio_ = 4.0;

        if (overdb > runDb_)
        {
            runDb_ = overdb + atCoef_ * (runDb_ - overdb);
            runRatio_ = aveRatio_ + ratAtCoef_ * (runRatio_ - aveRatio_);
        }
        else
        {
            runDb_ = overdb + relCoef_ * (runDb_ - overdb);
            runRatio_ = aveRatio_ + ratRelCoef_ * (runRatio_ - aveRatio_);
        }

        overdb = runDb_;
        aveRatio_ = runRatio_;

        const double cratio = allIn_ ? (12.0 + aveRatio_) : ratio_;
        const double gr = -overdb * (cratio - 1.0) / cratio;
        const double grv = std::exp(gr * kDb2Log);

        // Modificado por Israel Torres
        // El día 26/11/2026 21:09
        // alientostd@gmail.com
        if (satCount_ <= 0)
        {
            levelEnv_ += levelCoef_ * (det - levelEnv_);
            satDrive_ = overdb * kSatDrivePerDb * (1.0 + kSatLevelGain * levelEnv_);
            if (satDrive_ > kSatDriveMax)
                satDrive_ = kSatDriveMax;
            satCount_ = 16;
        }
        --satCount_;

        const double satK = kSatCubic * satDrive_ * satDrive_;
        const double wetLevel = grv * makeupV_;
        const double wetLeft = saturateSample(inLeft * wetLevel, satDrive_, satK);
        const double wetRight = saturateSample(inRight * wetLevel, satDrive_, satK);
        const double dry = 1.0 - mix_;

        // Modificado por Israel Torres
        // El día 27/11/2026 09:32
        // alientostd@gmail.com
        double outLeft;
        double outRight;
        if (listen)
        {
            outLeft = inLeft * (1.0 - grv) * mix_;
            outRight = inRight * (1.0 - grv) * mix_;
        }
        else
        {
            outLeft = wetLeft * mix_ + inLeft * dry;
            outRight = wetRight * mix_ + inRight * dry;
        }

        if (outL != nullptr)
            outL[i] = static_cast<TOut>(outLeft);
        if (outR != nullptr)
            outR[i] = static_cast<TOut>(outRight);
    }
}
} // namespace alientos
