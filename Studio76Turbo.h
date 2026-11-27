// Creado por Israel Torres
// El día 26/11/2026 20:08
// alientostd@gmail.com

#pragma once

namespace alientos {

// Creado por Israel Torres
// El día 26/11/2026 20:08
// alientostd@gmail.com
class Studio76TurboDSP
{
public:
    // Creado por Israel Torres
    // El día 26/11/2026 20:08
    // alientostd@gmail.com
    enum ParamId
    {
        kThreshold = 0,
        kRatio = 1,
        kAttack = 2,
        kRelease = 3,
        kMix = 4,
        kListen = 5,
        kGain = 6,
        kParamCount = 7
    };

    // Creado por Israel Torres
    // El día 26/11/2026 20:08
    // alientostd@gmail.com
    Studio76TurboDSP();

    // Creado por Israel Torres
    // El día 26/11/2026 20:08
    // alientostd@gmail.com
    ~Studio76TurboDSP();

    Studio76TurboDSP(const Studio76TurboDSP&) = delete;
    Studio76TurboDSP& operator=(const Studio76TurboDSP&) = delete;

    // Creado por Israel Torres
    // El día 26/11/2026 20:08
    // alientostd@gmail.com
    bool prepare(double sampleRate);

    // Creado por Israel Torres
    // El día 26/11/2026 20:08
    // alientostd@gmail.com
    void release();

    // Creado por Israel Torres
    // El día 26/11/2026 20:08
    // alientostd@gmail.com
    void reset();

    // Creado por Israel Torres
    // El día 26/11/2026 20:08
    // alientostd@gmail.com
    void setParam(int index, double value);

    // Creado por Israel Torres
    // El día 26/11/2026 20:08
    // alientostd@gmail.com
    double param(int index) const;

    // Creado por Israel Torres
    // El día 26/11/2026 20:08
    // alientostd@gmail.com
    bool isPrepared() const;

    // Creado por Israel Torres
    // El día 26/11/2026 20:08
    // alientostd@gmail.com
    double sampleRate() const;

    // Creado por Israel Torres
    // El día 26/11/2026 20:08
    // alientostd@gmail.com
    int tailFrames() const;

    // Creado por Israel Torres
    // El día 26/11/2026 20:08
    // alientostd@gmail.com
    // Modificado por Israel Torres
    // El día 26/11/2026 20:32
    // alientostd@gmail.com
    void process(const float* inL, const float* inR, const float* scL, const float* scR,
                 float* outL, float* outR, int frames);

    // Creado por Israel Torres
    // El día 26/11/2026 20:08
    // alientostd@gmail.com
    // Modificado por Israel Torres
    // El día 26/11/2026 20:32
    // alientostd@gmail.com
    void process64(const double* inL, const double* inR, const double* scL, const double* scR,
                   double* outL, double* outR, int frames);

private:
    // Creado por Israel Torres
    // El día 26/11/2026 20:08
    // alientostd@gmail.com
    void updateDerived();

    // Creado por Israel Torres
    // El día 26/11/2026 20:08
    // alientostd@gmail.com
    // Modificado por Israel Torres
    // El día 26/11/2026 20:32
    // alientostd@gmail.com
    template <typename TIn, typename TOut>
    void processTyped(const TIn* inL, const TIn* inR, const TIn* scL, const TIn* scR, TOut* outL,
                      TOut* outR, int frames);

    // Creado por Israel Torres
    // El día 26/11/2026 20:08
    // alientostd@gmail.com
    double params_[kParamCount];

    // Creado por Israel Torres
    // El día 26/11/2026 20:08
    // alientostd@gmail.com
    double sampleRate_;

    // Creado por Israel Torres
    // El día 26/11/2026 20:08
    // alientostd@gmail.com
    bool prepared_;

    // Creado por Israel Torres
    // El día 26/11/2026 20:08
    // alientostd@gmail.com
    double threshV_;

    // Creado por Israel Torres
    // El día 26/11/2026 20:08
    // alientostd@gmail.com
    double ratio_;

    // Creado por Israel Torres
    // El día 26/11/2026 20:08
    // alientostd@gmail.com
    bool allIn_;

    // Creado por Israel Torres
    // El día 26/11/2026 20:08
    // alientostd@gmail.com
    double makeupV_;

    // Creado por Israel Torres
    // El día 26/11/2026 20:08
    // alientostd@gmail.com
    double atCoef_;

    // Creado por Israel Torres
    // El día 26/11/2026 20:08
    // alientostd@gmail.com
    double relCoef_;

    // Creado por Israel Torres
    // El día 26/11/2026 20:08
    // alientostd@gmail.com
    double ratAtCoef_;

    // Creado por Israel Torres
    // El día 26/11/2026 20:08
    // alientostd@gmail.com
    double ratRelCoef_;

    // Creado por Israel Torres
    // El día 26/11/2026 20:08
    // alientostd@gmail.com
    double mix_;

    // Creado por Israel Torres
    // El día 26/11/2026 20:08
    // alientostd@gmail.com
    double runDb_;

    // Creado por Israel Torres
    // El día 26/11/2026 20:08
    // alientostd@gmail.com
    double runRatio_;

    // Creado por Israel Torres
    // El día 26/11/2026 20:08
    // alientostd@gmail.com
    double aveRatio_;

    // Creado por Israel Torres
    // El día 26/11/2026 20:56
    // alientostd@gmail.com
    double levelEnv_;

    // Creado por Israel Torres
    // El día 26/11/2026 20:56
    // alientostd@gmail.com
    double levelCoef_;

    // Creado por Israel Torres
    // El día 26/11/2026 21:06
    // alientostd@gmail.com
    double satDrive_;

    // Creado por Israel Torres
    // El día 26/11/2026 21:06
    // alientostd@gmail.com
    int satCount_;
};

} // namespace alientos
