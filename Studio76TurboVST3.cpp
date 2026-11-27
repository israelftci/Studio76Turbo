// Creado por Israel Torres
// El día 26/11/2026 20:08
// alientostd@gmail.com

// El encabezado de componente único debe incluirse antes que cualquier otro del SDK.
#include "public.sdk/source/vst/vstsinglecomponenteffect.h"

#include "Studio76Turbo.h"

#include "base/source/fstreamer.h"
#include "pluginterfaces/vst/ivstparameterchanges.h"
#include "pluginterfaces/vst/vstspeaker.h"
#include "public.sdk/source/main/pluginfactory.h"

namespace alientos {

using namespace Steinberg;
using namespace Steinberg::Vst;

// Creado por Israel Torres
// El día 26/11/2026 20:08
// alientostd@gmail.com
static const FUID kStudio76TurboUID(0x414C5354, 0x41533754, 0x53543637, 0x36545552);

// Creado por Israel Torres
// El día 26/11/2026 20:08
// alientostd@gmail.com
class Studio76TurboVST3 : public SingleComponentEffect
{
public:
    // Creado por Israel Torres
    // El día 26/11/2026 20:08
    // alientostd@gmail.com
    Studio76TurboVST3();

    // Creado por Israel Torres
    // El día 26/11/2026 20:08
    // alientostd@gmail.com
    ~Studio76TurboVST3() override;

    // Creado por Israel Torres
    // El día 26/11/2026 20:08
    // alientostd@gmail.com
    static FUnknown* createInstance(void* context);

    // Creado por Israel Torres
    // El día 26/11/2026 20:08
    // alientostd@gmail.com
    tresult PLUGIN_API initialize(FUnknown* context) override;

    // Creado por Israel Torres
    // El día 26/11/2026 20:08
    // alientostd@gmail.com
    tresult PLUGIN_API terminate() override;

    // Creado por Israel Torres
    // El día 26/11/2026 20:08
    // alientostd@gmail.com
    tresult PLUGIN_API setActive(TBool state) override;

    // Creado por Israel Torres
    // El día 26/11/2026 20:08
    // alientostd@gmail.com
    tresult PLUGIN_API setupProcessing(ProcessSetup& newSetup) override;

    // Creado por Israel Torres
    // El día 26/11/2026 20:08
    // alientostd@gmail.com
    tresult PLUGIN_API setBusArrangements(SpeakerArrangement* inputs, int32 numIns,
                                          SpeakerArrangement* outputs, int32 numOuts) override;

    // Creado por Israel Torres
    // El día 26/11/2026 20:08
    // alientostd@gmail.com
    tresult PLUGIN_API canProcessSampleSize(int32 symbolicSampleSize) override;

    // Creado por Israel Torres
    // El día 26/11/2026 20:08
    // alientostd@gmail.com
    uint32 PLUGIN_API getTailSamples() override;

    // Creado por Israel Torres
    // El día 26/11/2026 20:08
    // alientostd@gmail.com
    tresult PLUGIN_API process(ProcessData& data) override;

    // Creado por Israel Torres
    // El día 26/11/2026 20:08
    // alientostd@gmail.com
    tresult PLUGIN_API setState(IBStream* state) override;

    // Creado por Israel Torres
    // El día 26/11/2026 20:08
    // alientostd@gmail.com
    tresult PLUGIN_API getState(IBStream* state) override;

    // Creado por Israel Torres
    // El día 26/11/2026 20:08
    // alientostd@gmail.com
    tresult PLUGIN_API setEditorState(IBStream* state) override;

    // Creado por Israel Torres
    // El día 26/11/2026 20:08
    // alientostd@gmail.com
    tresult PLUGIN_API getEditorState(IBStream* state) override;

    // Creado por Israel Torres
    // El día 26/11/2026 20:08
    // alientostd@gmail.com
    tresult PLUGIN_API setParamNormalized(ParamID tag, ParamValue value) override;

private:
    // Creado por Israel Torres
    // El día 26/11/2026 20:08
    // alientostd@gmail.com
    tresult saveState(IBStream* state);

    // Creado por Israel Torres
    // El día 26/11/2026 20:08
    // alientostd@gmail.com
    tresult loadState(IBStream* state);

    // Creado por Israel Torres
    // El día 26/11/2026 20:08
    // alientostd@gmail.com
    void syncDSPParameters();

    // Creado por Israel Torres
    // El día 26/11/2026 20:08
    // alientostd@gmail.com
    Studio76TurboDSP dsp_;

    // Creado por Israel Torres
    // El día 26/11/2026 20:08
    // alientostd@gmail.com
    Parameter* parameters_[Studio76TurboDSP::kParamCount];
};

// Creado por Israel Torres
// El día 26/11/2026 20:08
// alientostd@gmail.com
Studio76TurboVST3::Studio76TurboVST3()
{
    for (int i = 0; i < Studio76TurboDSP::kParamCount; ++i)
        parameters_[i] = nullptr;
}

// Creado por Israel Torres
// El día 26/11/2026 20:08
// alientostd@gmail.com
Studio76TurboVST3::~Studio76TurboVST3()
{
    dsp_.release();
}

// Creado por Israel Torres
// El día 26/11/2026 20:08
// alientostd@gmail.com
FUnknown* Studio76TurboVST3::createInstance(void*)
{
    return static_cast<IAudioProcessor*>(new Studio76TurboVST3());
}

// Creado por Israel Torres
// El día 26/11/2026 20:08
// alientostd@gmail.com
tresult PLUGIN_API Studio76TurboVST3::initialize(FUnknown* context)
{
    if (parameters_[0] != nullptr)
        return kResultOk;

    const tresult result = SingleComponentEffect::initialize(context);
    if (result != kResultOk)
        return result;

    if (addAudioInput(STR16("Input"), SpeakerArr::kStereo) == nullptr)
        return kResultFalse;
    if (addAudioInput(STR16("Sidechain"), SpeakerArr::kStereo, kAux, 0) == nullptr)
        return kResultFalse;
    if (addAudioOutput(STR16("Output"), SpeakerArr::kStereo) == nullptr)
        return kResultFalse;

    RangeParameter* threshold = new RangeParameter(
        STR16("Threshold (dB)"), Studio76TurboDSP::kThreshold, STR16("dB"), -60.0, 0.0, 0.0, 60,
        ParameterInfo::kCanAutomate);
    threshold->setPrecision(0);
    parameters.addParameter(threshold);
    parameters_[Studio76TurboDSP::kThreshold] = threshold;

    StringListParameter* ratio = new StringListParameter(
        STR16("Ratio"), Studio76TurboDSP::kRatio, nullptr,
        ParameterInfo::kCanAutomate | ParameterInfo::kIsList);
    ratio->appendString(STR16("4"));
    ratio->appendString(STR16("8"));
    ratio->appendString(STR16("12"));
    ratio->appendString(STR16("20"));
    ratio->appendString(STR16("All"));
    parameters.addParameter(ratio);
    parameters_[Studio76TurboDSP::kRatio] = ratio;

    RangeParameter* attack = new RangeParameter(
        STR16("Attack (uS)"), Studio76TurboDSP::kAttack, STR16("uS"), 20.0, 2000.0, 20.0, 1980,
        ParameterInfo::kCanAutomate);
    attack->setPrecision(0);
    parameters.addParameter(attack);
    parameters_[Studio76TurboDSP::kAttack] = attack;

    RangeParameter* release = new RangeParameter(
        STR16("Release (mS)"), Studio76TurboDSP::kRelease, STR16("mS"), 20.0, 1000.0, 250.0, 980,
        ParameterInfo::kCanAutomate);
    release->setPrecision(0);
    parameters.addParameter(release);
    parameters_[Studio76TurboDSP::kRelease] = release;

    RangeParameter* mix = new RangeParameter(
        STR16("Mix (%)"), Studio76TurboDSP::kMix, STR16("%"), 0.0, 100.0, 100.0, 100,
        ParameterInfo::kCanAutomate);
    mix->setPrecision(0);
    parameters.addParameter(mix);
    parameters_[Studio76TurboDSP::kMix] = mix;

    // Creado por Israel Torres
    // El día 27/11/2026 09:32
    // alientostd@gmail.com
    RangeParameter* listen = new RangeParameter(
        STR16("Listen"), Studio76TurboDSP::kListen, nullptr, 0.0, 1.0, 0.0, 1,
        ParameterInfo::kCanAutomate);
    listen->setPrecision(0);
    parameters.addParameter(listen);
    parameters_[Studio76TurboDSP::kListen] = listen;

    RangeParameter* gain = new RangeParameter(
        STR16("Gain (dB)"), Studio76TurboDSP::kGain, STR16("dB"), -20.0, 24.0, 0.0, 44,
        ParameterInfo::kCanAutomate);
    gain->setPrecision(0);
    parameters.addParameter(gain);
    parameters_[Studio76TurboDSP::kGain] = gain;

    syncDSPParameters();
    return kResultOk;
}

// Creado por Israel Torres
// El día 26/11/2026 20:08
// alientostd@gmail.com
tresult PLUGIN_API Studio76TurboVST3::terminate()
{
    dsp_.release();

    for (int i = 0; i < Studio76TurboDSP::kParamCount; ++i)
        parameters_[i] = nullptr;

    return SingleComponentEffect::terminate();
}

// Creado por Israel Torres
// El día 26/11/2026 20:08
// alientostd@gmail.com
tresult PLUGIN_API Studio76TurboVST3::setActive(TBool state)
{
    if (state)
    {
        double sampleRate = processSetup.sampleRate;
        if (!(sampleRate > 0.0))
            sampleRate = 44100.0;
        if (!dsp_.prepare(sampleRate))
            return kResultFalse;
    }
    else
    {
        dsp_.release();
    }

    return SingleComponentEffect::setActive(state);
}

// Creado por Israel Torres
// El día 26/11/2026 20:08
// alientostd@gmail.com
tresult PLUGIN_API Studio76TurboVST3::setupProcessing(ProcessSetup& newSetup)
{
    const tresult result = SingleComponentEffect::setupProcessing(newSetup);
    if (result != kResultOk)
        return result;

    if (!dsp_.prepare(newSetup.sampleRate))
        return kResultFalse;

    return kResultOk;
}

// Creado por Israel Torres
// El día 26/11/2026 20:08
// alientostd@gmail.com
// Modificado por Israel Torres
// El día 26/11/2026 20:32
// alientostd@gmail.com
tresult PLUGIN_API Studio76TurboVST3::setBusArrangements(SpeakerArrangement* inputs, int32 numIns,
                                                         SpeakerArrangement* outputs, int32 numOuts)
{
    if ((numIns != 1 && numIns != 2) || numOuts != 1 || inputs == nullptr || outputs == nullptr)
        return kResultFalse;

    if (outputs[0] != SpeakerArr::kStereo)
        return kResultFalse;

    if (inputs[0] != SpeakerArr::kMono && inputs[0] != SpeakerArr::kStereo)
        return kResultFalse;

    if (numIns == 2 && inputs[1] != SpeakerArr::kStereo)
        return kResultFalse;

    return SingleComponentEffect::setBusArrangements(inputs, numIns, outputs, numOuts);
}

// Creado por Israel Torres
// El día 26/11/2026 20:08
// alientostd@gmail.com
tresult PLUGIN_API Studio76TurboVST3::canProcessSampleSize(int32 symbolicSampleSize)
{
    if (symbolicSampleSize == kSample32 || symbolicSampleSize == kSample64)
        return kResultTrue;
    return kResultFalse;
}

// Creado por Israel Torres
// El día 26/11/2026 20:08
// alientostd@gmail.com
uint32 PLUGIN_API Studio76TurboVST3::getTailSamples()
{
    return 0;
}

// Creado por Israel Torres
// El día 26/11/2026 20:08
// alientostd@gmail.com
// Modificado por Israel Torres
// El día 26/11/2026 20:32
// alientostd@gmail.com
tresult PLUGIN_API Studio76TurboVST3::process(ProcessData& data)
{
    if (data.symbolicSampleSize != kSample32 && data.symbolicSampleSize != kSample64)
        return kResultFalse;

    if (data.numSamples <= 0)
        return kResultOk;

    if (data.inputParameterChanges != nullptr)
    {
        const int32 parameterCount = data.inputParameterChanges->getParameterCount();
        for (int32 i = 0; i < parameterCount; ++i)
        {
            IParamValueQueue* queue = data.inputParameterChanges->getParameterData(i);
            if (queue == nullptr)
                continue;

            const int32 pointCount = queue->getPointCount();
            if (pointCount <= 0)
                continue;

            int32 sampleOffset = 0;
            ParamValue value = 0.0;
            if (queue->getPoint(pointCount - 1, sampleOffset, value) == kResultTrue)
            {
                const ParamID id = queue->getParameterId();
                if (id < static_cast<ParamID>(Studio76TurboDSP::kParamCount))
                    setParamNormalized(id, value);
            }
        }
    }

    syncDSPParameters();

    if (data.symbolicSampleSize == kSample32)
    {
        const float* inputLeft = nullptr;
        const float* inputRight = nullptr;
        if (data.numInputs > 0 && data.inputs != nullptr)
        {
            const AudioBusBuffers& inputBus = data.inputs[0];
            if (inputBus.channelBuffers32 != nullptr && inputBus.numChannels > 0)
            {
                inputLeft = inputBus.channelBuffers32[0];
                if (inputBus.numChannels > 1)
                    inputRight = inputBus.channelBuffers32[1];
                if (inputRight == nullptr)
                    inputRight = inputLeft;
            }
        }

        float* outputLeft = nullptr;
        float* outputRight = nullptr;
        if (data.numOutputs > 0 && data.outputs != nullptr)
        {
            AudioBusBuffers& outputBus = data.outputs[0];
            if (outputBus.channelBuffers32 != nullptr && outputBus.numChannels > 0)
            {
                outputLeft = outputBus.channelBuffers32[0];
                if (outputBus.numChannels > 1)
                    outputRight = outputBus.channelBuffers32[1];
            }
            outputBus.silenceFlags = 0;
        }

        const float* sideLeft = nullptr;
        const float* sideRight = nullptr;
        if (data.numInputs > 1 && data.inputs != nullptr)
        {
            AudioBus* sideBus = FCast<AudioBus>(audioInputs.at(1));
            if (sideBus != nullptr && sideBus->isActive())
            {
                const AudioBusBuffers& side = data.inputs[1];
                if (side.channelBuffers32 != nullptr && side.numChannels > 0)
                {
                    sideLeft = side.channelBuffers32[0];
                    sideRight = (side.numChannels > 1) ? side.channelBuffers32[1] : sideLeft;
                }
            }
        }

        dsp_.process(inputLeft, inputRight, sideLeft, sideRight, outputLeft, outputRight,
                     data.numSamples);
        return kResultOk;
    }

    const double* inputLeft = nullptr;
    const double* inputRight = nullptr;
    if (data.numInputs > 0 && data.inputs != nullptr)
    {
        const AudioBusBuffers& inputBus = data.inputs[0];
        if (inputBus.channelBuffers64 != nullptr && inputBus.numChannels > 0)
        {
            inputLeft = inputBus.channelBuffers64[0];
            if (inputBus.numChannels > 1)
                inputRight = inputBus.channelBuffers64[1];
            if (inputRight == nullptr)
                inputRight = inputLeft;
        }
    }

    double* outputLeft = nullptr;
    double* outputRight = nullptr;
    if (data.numOutputs > 0 && data.outputs != nullptr)
    {
        AudioBusBuffers& outputBus = data.outputs[0];
        if (outputBus.channelBuffers64 != nullptr && outputBus.numChannels > 0)
        {
            outputLeft = outputBus.channelBuffers64[0];
            if (outputBus.numChannels > 1)
                outputRight = outputBus.channelBuffers64[1];
        }
        outputBus.silenceFlags = 0;
    }

    const double* sideLeft = nullptr;
    const double* sideRight = nullptr;
    if (data.numInputs > 1 && data.inputs != nullptr)
    {
        AudioBus* sideBus = FCast<AudioBus>(audioInputs.at(1));
        if (sideBus != nullptr && sideBus->isActive())
        {
            const AudioBusBuffers& side = data.inputs[1];
            if (side.channelBuffers64 != nullptr && side.numChannels > 0)
            {
                sideLeft = side.channelBuffers64[0];
                sideRight = (side.numChannels > 1) ? side.channelBuffers64[1] : sideLeft;
            }
        }
    }

    dsp_.process64(inputLeft, inputRight, sideLeft, sideRight, outputLeft, outputRight,
                   data.numSamples);
    return kResultOk;
}

// Creado por Israel Torres
// El día 26/11/2026 20:08
// alientostd@gmail.com
tresult PLUGIN_API Studio76TurboVST3::setState(IBStream* state)
{
    return loadState(state);
}

// Creado por Israel Torres
// El día 26/11/2026 20:08
// alientostd@gmail.com
tresult PLUGIN_API Studio76TurboVST3::getState(IBStream* state)
{
    return saveState(state);
}

// Creado por Israel Torres
// El día 26/11/2026 20:08
// alientostd@gmail.com
tresult PLUGIN_API Studio76TurboVST3::setEditorState(IBStream* state)
{
    return loadState(state);
}

// Creado por Israel Torres
// El día 26/11/2026 20:08
// alientostd@gmail.com
tresult PLUGIN_API Studio76TurboVST3::getEditorState(IBStream* state)
{
    return saveState(state);
}

// Creado por Israel Torres
// El día 26/11/2026 20:08
// alientostd@gmail.com
tresult PLUGIN_API Studio76TurboVST3::setParamNormalized(ParamID tag, ParamValue value)
{
    if (tag >= static_cast<ParamID>(Studio76TurboDSP::kParamCount))
        return kResultFalse;

    Parameter* parameter = parameters_[tag];
    if (parameter == nullptr)
        return kResultFalse;

    const ParamValue plainValue = parameter->toPlain(value);
    const ParamValue normalizedValue = parameter->toNormalized(plainValue);
    return SingleComponentEffect::setParamNormalized(tag, normalizedValue);
}

// Creado por Israel Torres
// El día 26/11/2026 20:08
// alientostd@gmail.com
tresult Studio76TurboVST3::saveState(IBStream* state)
{
    if (state == nullptr)
        return kResultFalse;

    IBStreamer streamer(state, kLittleEndian);
    if (!streamer.writeInt32(1))
        return kResultFalse;

    for (int i = 0; i < Studio76TurboDSP::kParamCount; ++i)
    {
        const ParamValue value = (parameters_[i] != nullptr) ? parameters_[i]->getNormalized() : 0.0;
        if (!streamer.writeDouble(value))
            return kResultFalse;
    }

    return kResultTrue;
}

// Creado por Israel Torres
// El día 26/11/2026 20:08
// alientostd@gmail.com
tresult Studio76TurboVST3::loadState(IBStream* state)
{
    if (state == nullptr)
        return kResultFalse;

    IBStreamer streamer(state, kLittleEndian);
    int32 version = 0;
    if (!streamer.readInt32(version))
        return kResultFalse;
    if (version != 1)
        return kResultFalse;

    for (int i = 0; i < Studio76TurboDSP::kParamCount; ++i)
    {
        double value = 0.0;
        if (!streamer.readDouble(value))
            return kResultFalse;
        if (parameters_[i] != nullptr)
            setParamNormalized(static_cast<ParamID>(i), value);
    }

    syncDSPParameters();
    return kResultTrue;
}

// Creado por Israel Torres
// El día 26/11/2026 20:08
// alientostd@gmail.com
void Studio76TurboVST3::syncDSPParameters()
{
    for (int i = 0; i < Studio76TurboDSP::kParamCount; ++i)
    {
        if (parameters_[i] != nullptr)
            dsp_.setParam(i, parameters_[i]->toPlain(parameters_[i]->getNormalized()));
    }
}

} // namespace alientos

using namespace Steinberg::Vst;

// Creado por Israel Torres
// El día 26/11/2026 20:08
// alientostd@gmail.com
bool InitModule()
{
    return true;
}

// Creado por Israel Torres
// El día 26/11/2026 20:08
// alientostd@gmail.com
bool DeinitModule()
{
    return true;
}

// Creado por Israel Torres
// El día 26/11/2026 20:08
// alientostd@gmail.com
BEGIN_FACTORY_DEF("Aliento Studio", "", "")
    DEF_CLASS2(INLINE_UID_FROM_FUID(alientos::kStudio76TurboUID), PClassInfo::kManyInstances,
               kVstAudioEffectClass, "Studio 76 Turbo", 0, "Fx", "1.0.0", kVstVersionString,
               alientos::Studio76TurboVST3::createInstance)
END_FACTORY
