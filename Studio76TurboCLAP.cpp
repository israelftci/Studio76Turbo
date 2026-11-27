// Creado por Israel Torres
// El día 26/11/2026 20:08
// alientostd@gmail.com

#include "Studio76Turbo.h"

#include "clap/clap.h"

#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>

namespace alientos {

// Creado por Israel Torres
// El día 26/11/2026 20:08
// alientostd@gmail.com
static constexpr const char* kPluginId = "com.alientostudio.studio76turbo";

// Creado por Israel Torres
// El día 26/11/2026 20:08
// alientostd@gmail.com
static constexpr const char* kPluginName = "Studio 76 Turbo";

// Creado por Israel Torres
// El día 26/11/2026 20:08
// alientostd@gmail.com
static constexpr const char* kPluginVendor = "Aliento Studio";

// Creado por Israel Torres
// El día 26/11/2026 20:08
// alientostd@gmail.com
static constexpr const char* kPluginVersion = "1.0.0";

// Creado por Israel Torres
// El día 26/11/2026 20:08
// alientostd@gmail.com
static constexpr const char* kPluginDescription = "Fast attack compressor with program dependent release.";

// Creado por Israel Torres
// El día 26/11/2026 20:08
// alientostd@gmail.com
struct ParamDescription
{
    // Creado por Israel Torres
    // El día 26/11/2026 20:08
    // alientostd@gmail.com
    clap_id id;

    // Creado por Israel Torres
    // El día 26/11/2026 20:08
    // alientostd@gmail.com
    const char* name;

    // Creado por Israel Torres
    // El día 26/11/2026 20:08
    // alientostd@gmail.com
    double minValue;

    // Creado por Israel Torres
    // El día 26/11/2026 20:08
    // alientostd@gmail.com
    double maxValue;

    // Creado por Israel Torres
    // El día 26/11/2026 20:08
    // alientostd@gmail.com
    double defaultValue;
};

// Creado por Israel Torres
// El día 26/11/2026 20:08
// alientostd@gmail.com
static constexpr ParamDescription kParamDescriptions[Studio76TurboDSP::kParamCount] = {
    {Studio76TurboDSP::kThreshold, "Threshold (dB)", -60.0, 0.0, 0.0},
    {Studio76TurboDSP::kRatio, "Ratio", 0.0, 4.0, 0.0},
    {Studio76TurboDSP::kAttack, "Attack (uS)", 20.0, 2000.0, 20.0},
    {Studio76TurboDSP::kRelease, "Release (mS)", 20.0, 1000.0, 250.0},
    {Studio76TurboDSP::kMix, "Mix (%)", 0.0, 100.0, 100.0},
    {Studio76TurboDSP::kListen, "Listen", 0.0, 1.0, 0.0},
    {Studio76TurboDSP::kGain, "Gain (dB)", -20.0, 24.0, 0.0}};

// Creado por Israel Torres
// El día 26/11/2026 20:08
// alientostd@gmail.com
static const char* const kPluginFeatures[] = {CLAP_PLUGIN_FEATURE_AUDIO_EFFECT,
                                              CLAP_PLUGIN_FEATURE_STEREO,
                                              CLAP_PLUGIN_FEATURE_COMPRESSOR, nullptr};

// Creado por Israel Torres
// El día 26/11/2026 20:08
// alientostd@gmail.com
static const clap_plugin_descriptor_t kPluginDescriptor = {CLAP_VERSION_INIT,
                                                          kPluginId,
                                                          kPluginName,
                                                          kPluginVendor,
                                                          "",
                                                          "",
                                                          "",
                                                          kPluginVersion,
                                                          kPluginDescription,
                                                          kPluginFeatures};

// Creado por Israel Torres
// El día 26/11/2026 20:08
// alientostd@gmail.com
struct StateBlob
{
    // Creado por Israel Torres
    // El día 26/11/2026 20:08
    // alientostd@gmail.com
    uint32_t magic;

    // Creado por Israel Torres
    // El día 26/11/2026 20:08
    // alientostd@gmail.com
    uint32_t version;

    // Creado por Israel Torres
    // El día 26/11/2026 20:08
    // alientostd@gmail.com
    double params[Studio76TurboDSP::kParamCount];
};

// Creado por Israel Torres
// El día 26/11/2026 20:08
// alientostd@gmail.com
static constexpr uint32_t kStateMagic = 0x53373654u;

// Creado por Israel Torres
// El día 26/11/2026 20:08
// alientostd@gmail.com
class Studio76TurboCLAP
{
public:
    // Creado por Israel Torres
    // El día 26/11/2026 20:08
    // alientostd@gmail.com
    Studio76TurboCLAP();

    // Creado por Israel Torres
    // El día 26/11/2026 20:08
    // alientostd@gmail.com
    ~Studio76TurboCLAP();

    Studio76TurboCLAP(const Studio76TurboCLAP&) = delete;
    Studio76TurboCLAP& operator=(const Studio76TurboCLAP&) = delete;

    // Creado por Israel Torres
    // El día 26/11/2026 20:08
    // alientostd@gmail.com
    const clap_plugin_t* clapPlugin() const { return &plugin_; }

private:
    // Creado por Israel Torres
    // El día 26/11/2026 20:08
    // alientostd@gmail.com
    static Studio76TurboCLAP* self(const clap_plugin_t* plugin)
    {
        return static_cast<Studio76TurboCLAP*>(plugin->plugin_data);
    }

    static bool CLAP_ABI pluginInit(const clap_plugin_t* plugin);
    static void CLAP_ABI pluginDestroy(const clap_plugin_t* plugin);
    static bool CLAP_ABI pluginActivate(const clap_plugin_t* plugin, double sampleRate,
                                        uint32_t minFrames, uint32_t maxFrames);
    static void CLAP_ABI pluginDeactivate(const clap_plugin_t* plugin);
    static bool CLAP_ABI pluginStartProcessing(const clap_plugin_t* plugin);
    static void CLAP_ABI pluginStopProcessing(const clap_plugin_t* plugin);
    static void CLAP_ABI pluginReset(const clap_plugin_t* plugin);
    static clap_process_status CLAP_ABI pluginProcess(const clap_plugin_t* plugin,
                                                      const clap_process_t* process);
    static const void* CLAP_ABI pluginGetExtension(const clap_plugin_t* plugin, const char* id);

public:
    static uint32_t CLAP_ABI paramsCount(const clap_plugin_t* plugin);
    static bool CLAP_ABI paramsGetInfo(const clap_plugin_t* plugin, uint32_t index,
                                       clap_param_info_t* info);
    static bool CLAP_ABI paramsGetValue(const clap_plugin_t* plugin, clap_id id, double* value);
    static bool CLAP_ABI paramsValueToText(const clap_plugin_t* plugin, clap_id id, double value,
                                           char* buffer, uint32_t capacity);
    static bool CLAP_ABI paramsTextToValue(const clap_plugin_t* plugin, clap_id id,
                                           const char* text, double* value);
    static void CLAP_ABI paramsFlush(const clap_plugin_t* plugin, const clap_input_events_t* in,
                                     const clap_output_events_t* out);

    static uint32_t CLAP_ABI audioPortsCount(const clap_plugin_t* plugin, bool isInput);
    static bool CLAP_ABI audioPortsGet(const clap_plugin_t* plugin, uint32_t index, bool isInput,
                                       clap_audio_port_info_t* info);

    static uint32_t CLAP_ABI tailGet(const clap_plugin_t* plugin);

    static bool CLAP_ABI stateSave(const clap_plugin_t* plugin, const clap_ostream_t* stream);
    static bool CLAP_ABI stateLoad(const clap_plugin_t* plugin, const clap_istream_t* stream);

private:
    // Creado por Israel Torres
    // El día 26/11/2026 20:08
    // alientostd@gmail.com
    bool init();
    bool activate(double sampleRate, uint32_t minFrames, uint32_t maxFrames);
    void deactivate();
    bool startProcessing();
    void stopProcessing();
    void reset();
    clap_process_status process(const clap_process_t* processData);
    const void* getExtension(const char* id);

    // Creado por Israel Torres
    // El día 26/11/2026 20:08
    // alientostd@gmail.com
    void applyEvents(const clap_input_events_t* events);
    void setParamValue(int index, double value);
    double paramValue(int index) const;
    void syncDSP();

    // Creado por Israel Torres
    // El día 26/11/2026 20:08
    // alientostd@gmail.com
    clap_plugin_t plugin_;

    // Creado por Israel Torres
    // El día 26/11/2026 20:08
    // alientostd@gmail.com
    Studio76TurboDSP dsp_;

    // Creado por Israel Torres
    // El día 26/11/2026 20:08
    // alientostd@gmail.com
    double params_[Studio76TurboDSP::kParamCount];
};

// Creado por Israel Torres
// El día 26/11/2026 20:08
// alientostd@gmail.com
static const clap_plugin_params_t kParamsExtension = {
    Studio76TurboCLAP::paramsCount,          Studio76TurboCLAP::paramsGetInfo,
    Studio76TurboCLAP::paramsGetValue,       Studio76TurboCLAP::paramsValueToText,
    Studio76TurboCLAP::paramsTextToValue,    Studio76TurboCLAP::paramsFlush};

// Creado por Israel Torres
// El día 26/11/2026 20:08
// alientostd@gmail.com
static const clap_plugin_audio_ports_t kAudioPortsExtension = {
    Studio76TurboCLAP::audioPortsCount, Studio76TurboCLAP::audioPortsGet};

// Creado por Israel Torres
// El día 26/11/2026 20:08
// alientostd@gmail.com
static const clap_plugin_tail_t kTailExtension = {Studio76TurboCLAP::tailGet};

// Creado por Israel Torres
// El día 26/11/2026 20:08
// alientostd@gmail.com
static const clap_plugin_state_t kStateExtension = {Studio76TurboCLAP::stateSave,
                                                    Studio76TurboCLAP::stateLoad};

// Creado por Israel Torres
// El día 26/11/2026 20:08
// alientostd@gmail.com
Studio76TurboCLAP::Studio76TurboCLAP()
{
    plugin_.desc = &kPluginDescriptor;
    plugin_.plugin_data = this;
    plugin_.init = &Studio76TurboCLAP::pluginInit;
    plugin_.destroy = &Studio76TurboCLAP::pluginDestroy;
    plugin_.activate = &Studio76TurboCLAP::pluginActivate;
    plugin_.deactivate = &Studio76TurboCLAP::pluginDeactivate;
    plugin_.start_processing = &Studio76TurboCLAP::pluginStartProcessing;
    plugin_.stop_processing = &Studio76TurboCLAP::pluginStopProcessing;
    plugin_.reset = &Studio76TurboCLAP::pluginReset;
    plugin_.process = &Studio76TurboCLAP::pluginProcess;
    plugin_.get_extension = &Studio76TurboCLAP::pluginGetExtension;
    plugin_.on_main_thread = nullptr;

    for (int i = 0; i < Studio76TurboDSP::kParamCount; ++i)
        params_[i] = kParamDescriptions[i].defaultValue;
}

// Creado por Israel Torres
// El día 26/11/2026 20:08
// alientostd@gmail.com
Studio76TurboCLAP::~Studio76TurboCLAP()
{
    dsp_.release();
}

// Creado por Israel Torres
// El día 26/11/2026 20:08
// alientostd@gmail.com
bool CLAP_ABI Studio76TurboCLAP::pluginInit(const clap_plugin_t* plugin)
{
    return self(plugin)->init();
}

// Creado por Israel Torres
// El día 26/11/2026 20:08
// alientostd@gmail.com
void CLAP_ABI Studio76TurboCLAP::pluginDestroy(const clap_plugin_t* plugin)
{
    delete self(plugin);
}

// Creado por Israel Torres
// El día 26/11/2026 20:08
// alientostd@gmail.com
bool CLAP_ABI Studio76TurboCLAP::pluginActivate(const clap_plugin_t* plugin, double sampleRate,
                                                uint32_t minFrames, uint32_t maxFrames)
{
    return self(plugin)->activate(sampleRate, minFrames, maxFrames);
}

// Creado por Israel Torres
// El día 26/11/2026 20:08
// alientostd@gmail.com
void CLAP_ABI Studio76TurboCLAP::pluginDeactivate(const clap_plugin_t* plugin)
{
    self(plugin)->deactivate();
}

// Creado por Israel Torres
// El día 26/11/2026 20:08
// alientostd@gmail.com
bool CLAP_ABI Studio76TurboCLAP::pluginStartProcessing(const clap_plugin_t* plugin)
{
    return self(plugin)->startProcessing();
}

// Creado por Israel Torres
// El día 26/11/2026 20:08
// alientostd@gmail.com
void CLAP_ABI Studio76TurboCLAP::pluginStopProcessing(const clap_plugin_t* plugin)
{
    self(plugin)->stopProcessing();
}

// Creado por Israel Torres
// El día 26/11/2026 20:08
// alientostd@gmail.com
void CLAP_ABI Studio76TurboCLAP::pluginReset(const clap_plugin_t* plugin)
{
    self(plugin)->reset();
}

// Creado por Israel Torres
// El día 26/11/2026 20:08
// alientostd@gmail.com
clap_process_status CLAP_ABI Studio76TurboCLAP::pluginProcess(const clap_plugin_t* plugin,
                                                              const clap_process_t* process)
{
    return self(plugin)->process(process);
}

// Creado por Israel Torres
// El día 26/11/2026 20:08
// alientostd@gmail.com
const void* CLAP_ABI Studio76TurboCLAP::pluginGetExtension(const clap_plugin_t* plugin,
                                                           const char* id)
{
    return self(plugin)->getExtension(id);
}

// Creado por Israel Torres
// El día 26/11/2026 20:08
// alientostd@gmail.com
bool Studio76TurboCLAP::init()
{
    return true;
}

// Creado por Israel Torres
// El día 26/11/2026 20:08
// alientostd@gmail.com
bool Studio76TurboCLAP::activate(double sampleRate, uint32_t, uint32_t)
{
    for (int i = 0; i < Studio76TurboDSP::kParamCount; ++i)
        dsp_.setParam(i, params_[i]);

    return dsp_.prepare(sampleRate);
}

// Creado por Israel Torres
// El día 26/11/2026 20:08
// alientostd@gmail.com
void Studio76TurboCLAP::deactivate()
{
    dsp_.release();
}

// Creado por Israel Torres
// El día 26/11/2026 20:08
// alientostd@gmail.com
bool Studio76TurboCLAP::startProcessing()
{
    return true;
}

// Creado por Israel Torres
// El día 26/11/2026 20:08
// alientostd@gmail.com
void Studio76TurboCLAP::stopProcessing()
{
}

// Creado por Israel Torres
// El día 26/11/2026 20:08
// alientostd@gmail.com
void Studio76TurboCLAP::reset()
{
    dsp_.reset();
}

// Creado por Israel Torres
// El día 26/11/2026 20:08
// alientostd@gmail.com
// Modificado por Israel Torres
// El día 26/11/2026 20:32
// alientostd@gmail.com
clap_process_status Studio76TurboCLAP::process(const clap_process_t* processData)
{
    if (processData == nullptr)
        return CLAP_PROCESS_ERROR;

    if (processData->in_events != nullptr)
        applyEvents(processData->in_events);

    syncDSP();

    const uint32_t frames = processData->frames_count;
    if (frames == 0)
        return CLAP_PROCESS_CONTINUE;
    if (frames > 0x7FFFFFFFu)
        return CLAP_PROCESS_ERROR;

    const int sampleCount = static_cast<int>(frames);
    const clap_audio_buffer_t* input =
        (processData->audio_inputs != nullptr && processData->audio_inputs_count > 0)
            ? &processData->audio_inputs[0]
            : nullptr;
    clap_audio_buffer_t* output =
        (processData->audio_outputs != nullptr && processData->audio_outputs_count > 0)
            ? &processData->audio_outputs[0]
            : nullptr;
    const clap_audio_buffer_t* sidechain =
        (processData->audio_inputs != nullptr && processData->audio_inputs_count > 1)
            ? &processData->audio_inputs[1]
            : nullptr;

    if (output != nullptr)
        output->constant_mask = 0;

    const bool hasInput32 = (input != nullptr && input->data32 != nullptr);
    const bool hasInput64 = (input != nullptr && input->data64 != nullptr);
    const bool hasOutput32 = (output != nullptr && output->data32 != nullptr);
    const bool hasOutput64 = (output != nullptr && output->data64 != nullptr);

    const float* inputLeft32 = (hasInput32 && input->channel_count > 0) ? input->data32[0] : nullptr;
    const float* inputRight32 =
        (hasInput32 && input->channel_count > 1) ? input->data32[1] : inputLeft32;
    const double* inputLeft64 =
        (hasInput64 && input->channel_count > 0) ? input->data64[0] : nullptr;
    const double* inputRight64 =
        (hasInput64 && input->channel_count > 1) ? input->data64[1] : inputLeft64;

    float* outputLeft32 = (hasOutput32 && output->channel_count > 0) ? output->data32[0] : nullptr;
    float* outputRight32 = (hasOutput32 && output->channel_count > 1) ? output->data32[1] : nullptr;
    double* outputLeft64 =
        (hasOutput64 && output->channel_count > 0) ? output->data64[0] : nullptr;
    double* outputRight64 =
        (hasOutput64 && output->channel_count > 1) ? output->data64[1] : nullptr;

    const float* sideLeft32 = (sidechain != nullptr && sidechain->data32 != nullptr &&
                               sidechain->channel_count > 0)
                                  ? sidechain->data32[0]
                                  : nullptr;
    const float* sideRight32 = (sidechain != nullptr && sidechain->data32 != nullptr &&
                                sidechain->channel_count > 1)
                                   ? sidechain->data32[1]
                                   : sideLeft32;
    const double* sideLeft64 = (sidechain != nullptr && sidechain->data64 != nullptr &&
                                sidechain->channel_count > 0)
                                   ? sidechain->data64[0]
                                   : nullptr;
    const double* sideRight64 = (sidechain != nullptr && sidechain->data64 != nullptr &&
                                 sidechain->channel_count > 1)
                                    ? sidechain->data64[1]
                                    : sideLeft64;

    if (hasInput32 && hasOutput32)
        dsp_.process(inputLeft32, inputRight32, sideLeft32, sideRight32, outputLeft32,
                     outputRight32, sampleCount);
    else if (hasInput64 && hasOutput64)
        dsp_.process64(inputLeft64, inputRight64, sideLeft64, sideRight64, outputLeft64,
                       outputRight64, sampleCount);
    else if (hasInput32)
        dsp_.process(inputLeft32, inputRight32, sideLeft32, sideRight32, nullptr, nullptr,
                     sampleCount);
    else if (hasInput64)
        dsp_.process64(inputLeft64, inputRight64, sideLeft64, sideRight64, nullptr, nullptr,
                       sampleCount);
    else if (hasOutput32)
        dsp_.process(nullptr, nullptr, nullptr, nullptr, outputLeft32, outputRight32, sampleCount);
    else if (hasOutput64)
        dsp_.process64(nullptr, nullptr, nullptr, nullptr, outputLeft64, outputRight64,
                       sampleCount);
    else
        dsp_.process(nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, sampleCount);

    return CLAP_PROCESS_CONTINUE;
}

// Creado por Israel Torres
// El día 26/11/2026 20:08
// alientostd@gmail.com
const void* Studio76TurboCLAP::getExtension(const char* id)
{
    if (id == nullptr)
        return nullptr;

    if (std::strcmp(id, CLAP_EXT_PARAMS) == 0)
        return &kParamsExtension;
    if (std::strcmp(id, CLAP_EXT_AUDIO_PORTS) == 0)
        return &kAudioPortsExtension;
    if (std::strcmp(id, CLAP_EXT_TAIL) == 0)
        return &kTailExtension;
    if (std::strcmp(id, CLAP_EXT_STATE) == 0)
        return &kStateExtension;

    return nullptr;
}

// Creado por Israel Torres
// El día 26/11/2026 20:08
// alientostd@gmail.com
void Studio76TurboCLAP::applyEvents(const clap_input_events_t* events)
{
    if (events == nullptr || events->size == nullptr || events->get == nullptr)
        return;

    const uint32_t count = events->size(events);
    for (uint32_t i = 0; i < count; ++i)
    {
        const clap_event_header_t* header = events->get(events, i);
        if (header == nullptr)
            continue;
        if (header->space_id != CLAP_CORE_EVENT_SPACE_ID)
            continue;
        if (header->type != CLAP_EVENT_PARAM_VALUE)
            continue;

        const clap_event_param_value_t* event =
            reinterpret_cast<const clap_event_param_value_t*>(header);
        setParamValue(static_cast<int>(event->param_id), event->value);
    }
}

// Creado por Israel Torres
// El día 26/11/2026 20:08
// alientostd@gmail.com
void Studio76TurboCLAP::setParamValue(int index, double value)
{
    if (index < 0 || index >= Studio76TurboDSP::kParamCount)
        return;

    if (!(value == value))
        return;

    const ParamDescription& description = kParamDescriptions[index];
    if (value < description.minValue)
        value = description.minValue;
    else if (value > description.maxValue)
        value = description.maxValue;

    if (index == Studio76TurboDSP::kRatio)
        params_[index] = std::floor(value + 0.5);
    else if (index == Studio76TurboDSP::kListen)
        params_[index] = (value >= 0.5) ? 1.0 : 0.0;
    else
        params_[index] = value;
}

// Creado por Israel Torres
// El día 26/11/2026 20:08
// alientostd@gmail.com
double Studio76TurboCLAP::paramValue(int index) const
{
    if (index < 0 || index >= Studio76TurboDSP::kParamCount)
        return 0.0;

    return params_[index];
}

// Creado por Israel Torres
// El día 26/11/2026 20:08
// alientostd@gmail.com
void Studio76TurboCLAP::syncDSP()
{
    for (int i = 0; i < Studio76TurboDSP::kParamCount; ++i)
        dsp_.setParam(i, params_[i]);
}

// Creado por Israel Torres
// El día 26/11/2026 20:08
// alientostd@gmail.com
uint32_t CLAP_ABI Studio76TurboCLAP::paramsCount(const clap_plugin_t*)
{
    return Studio76TurboDSP::kParamCount;
}

// Creado por Israel Torres
// El día 26/11/2026 20:08
// alientostd@gmail.com
bool CLAP_ABI Studio76TurboCLAP::paramsGetInfo(const clap_plugin_t*, uint32_t index,
                                               clap_param_info_t* info)
{
    if (info == nullptr || index >= Studio76TurboDSP::kParamCount)
        return false;

    const ParamDescription& description = kParamDescriptions[index];
    std::memset(info, 0, sizeof(*info));
    info->id = description.id;

    if (index == Studio76TurboDSP::kRatio || index == Studio76TurboDSP::kAttack ||
             index == Studio76TurboDSP::kRelease || index == Studio76TurboDSP::kListen)
        info->flags = CLAP_PARAM_IS_AUTOMATABLE | CLAP_PARAM_IS_STEPPED;
    else
        info->flags = CLAP_PARAM_IS_AUTOMATABLE;

    std::snprintf(info->name, sizeof(info->name), "%s", description.name);
    info->min_value = description.minValue;
    info->max_value = description.maxValue;
    info->default_value = description.defaultValue;
    info->cookie = nullptr;
    return true;
}

// Creado por Israel Torres
// El día 26/11/2026 20:08
// alientostd@gmail.com
bool CLAP_ABI Studio76TurboCLAP::paramsGetValue(const clap_plugin_t* plugin, clap_id id,
                                                double* value)
{
    if (value == nullptr || id >= Studio76TurboDSP::kParamCount)
        return false;

    *value = self(plugin)->paramValue(static_cast<int>(id));
    return true;
}

// Creado por Israel Torres
// El día 26/11/2026 20:08
// alientostd@gmail.com
bool CLAP_ABI Studio76TurboCLAP::paramsValueToText(const clap_plugin_t* plugin, clap_id id,
                                                   double value, char* buffer, uint32_t capacity)
{
    if (buffer == nullptr || capacity == 0 || plugin == nullptr ||
        id >= Studio76TurboDSP::kParamCount)
        return false;

    if (id == Studio76TurboDSP::kRatio)
    {
        static const char* const names[5] = {"4", "8", "12", "20", "All"};
        int index = static_cast<int>(std::floor(value + 0.5));
        if (index < 0)
            index = 0;
        else if (index > 4)
            index = 4;
        std::snprintf(buffer, capacity, "%s", names[index]);
        return true;
    }

    const ParamDescription& description = kParamDescriptions[id];
    if (value < description.minValue)
        value = description.minValue;
    else if (value > description.maxValue)
        value = description.maxValue;

    std::snprintf(buffer, capacity, "%d", static_cast<int>(std::llround(value)));
    return true;
}

// Creado por Israel Torres
// El día 26/11/2026 20:08
// alientostd@gmail.com
bool CLAP_ABI Studio76TurboCLAP::paramsTextToValue(const clap_plugin_t*, clap_id id,
                                                   const char* text, double* value)
{
    if (text == nullptr || value == nullptr || id >= Studio76TurboDSP::kParamCount)
        return false;

    if (id == Studio76TurboDSP::kRatio)
    {
        if (std::strcmp(text, "All") == 0 || std::strcmp(text, "all") == 0)
        {
            *value = 4.0;
            return true;
        }

        char* end = nullptr;
        const double parsed = std::strtod(text, &end);
        if (end == text)
            return false;

        if (parsed == 4.0)
            *value = 0.0;
        else if (parsed == 8.0)
            *value = 1.0;
        else if (parsed == 12.0)
            *value = 2.0;
        else if (parsed == 20.0)
            *value = 3.0;
        else
            return false;

        return true;
    }

    char* end = nullptr;
    const double parsed = std::strtod(text, &end);
    if (end == text)
        return false;

    const ParamDescription& description = kParamDescriptions[id];
    double result = parsed;
    if (id == Studio76TurboDSP::kAttack || id == Studio76TurboDSP::kRelease)
        result = std::floor(parsed + 0.5);
    else
        result = std::floor(parsed * 10.0 + 0.5) / 10.0;

    if (result < description.minValue)
        result = description.minValue;
    else if (result > description.maxValue)
        result = description.maxValue;

    *value = result;
    return true;
}

// Creado por Israel Torres
// El día 26/11/2026 20:08
// alientostd@gmail.com
void CLAP_ABI Studio76TurboCLAP::paramsFlush(const clap_plugin_t* plugin,
                                             const clap_input_events_t* in,
                                             const clap_output_events_t*)
{
    Studio76TurboCLAP* object = self(plugin);
    object->applyEvents(in);
    object->syncDSP();
}

// Creado por Israel Torres
// El día 26/11/2026 20:08
// alientostd@gmail.com
// Modificado por Israel Torres
// El día 26/11/2026 20:32
// alientostd@gmail.com
uint32_t CLAP_ABI Studio76TurboCLAP::audioPortsCount(const clap_plugin_t*, bool isInput)
{
    return isInput ? 2u : 1u;
}

// Creado por Israel Torres
// El día 26/11/2026 20:08
// alientostd@gmail.com
// Modificado por Israel Torres
// El día 26/11/2026 20:32
// alientostd@gmail.com
bool CLAP_ABI Studio76TurboCLAP::audioPortsGet(const clap_plugin_t*, uint32_t index, bool isInput,
                                               clap_audio_port_info_t* info)
{
    if (info == nullptr)
        return false;

    if (isInput)
    {
        if (index > 1)
            return false;

        std::memset(info, 0, sizeof(*info));
        info->id = index;
        std::snprintf(info->name, sizeof(info->name), "%s", (index == 0) ? "Input" : "Sidechain");
        info->flags = (index == 0) ? CLAP_AUDIO_PORT_IS_MAIN : 0;
        info->channel_count = 2;
        info->port_type = CLAP_PORT_STEREO;
        info->in_place_pair = CLAP_INVALID_ID;
        return true;
    }

    if (index != 0)
        return false;

    std::memset(info, 0, sizeof(*info));
    info->id = 2;
    std::snprintf(info->name, sizeof(info->name), "%s", "Output");
    info->flags = CLAP_AUDIO_PORT_IS_MAIN;
    info->channel_count = 2;
    info->port_type = CLAP_PORT_STEREO;
    info->in_place_pair = CLAP_INVALID_ID;
    return true;
}

// Creado por Israel Torres
// El día 26/11/2026 20:08
// alientostd@gmail.com
uint32_t CLAP_ABI Studio76TurboCLAP::tailGet(const clap_plugin_t*)
{
    return 0;
}

// Creado por Israel Torres
// El día 26/11/2026 20:08
// alientostd@gmail.com
bool CLAP_ABI Studio76TurboCLAP::stateSave(const clap_plugin_t* plugin,
                                           const clap_ostream_t* stream)
{
    if (stream == nullptr || stream->write == nullptr)
        return false;

    const Studio76TurboCLAP* object = self(plugin);
    StateBlob blob = {};
    blob.magic = kStateMagic;
    blob.version = 1;
    for (int i = 0; i < Studio76TurboDSP::kParamCount; ++i)
        blob.params[i] = object->paramValue(i);

    const char* data = reinterpret_cast<const char*>(&blob);
    int64_t total = 0;
    const int64_t size = static_cast<int64_t>(sizeof(blob));
    while (total < size)
    {
        const int64_t written =
            stream->write(stream, data + total, static_cast<uint64_t>(size - total));
        if (written <= 0)
            return false;
        total += written;
    }

    return true;
}

// Creado por Israel Torres
// El día 26/11/2026 20:08
// alientostd@gmail.com
bool CLAP_ABI Studio76TurboCLAP::stateLoad(const clap_plugin_t* plugin,
                                           const clap_istream_t* stream)
{
    if (stream == nullptr || stream->read == nullptr)
        return false;

    uint32_t magic = 0;
    uint32_t version = 0;
    int64_t total = 0;
    char* header = reinterpret_cast<char*>(&magic);
    while (total < 4)
    {
        const int64_t obtained = stream->read(stream, header + total, 4 - total);
        if (obtained <= 0)
            return false;
        total += obtained;
    }
    total = 0;
    header = reinterpret_cast<char*>(&version);
    while (total < 4)
    {
        const int64_t obtained = stream->read(stream, header + total, 4 - total);
        if (obtained <= 0)
            return false;
        total += obtained;
    }

    if (magic != kStateMagic || version != 1)
        return false;

    double values[Studio76TurboDSP::kParamCount] = {};
    char* data = reinterpret_cast<char*>(values);
    const int64_t size = static_cast<int64_t>(sizeof(values));
    total = 0;
    while (total < size)
    {
        const int64_t obtained =
            stream->read(stream, data + total, static_cast<uint64_t>(size - total));
        if (obtained <= 0)
            return false;
        total += obtained;
    }

    Studio76TurboCLAP* object = self(plugin);
    for (int i = 0; i < Studio76TurboDSP::kParamCount; ++i)
        object->setParamValue(i, values[i]);

    object->syncDSP();
    return true;
}

// Creado por Israel Torres
// El día 26/11/2026 20:08
// alientostd@gmail.com
static uint32_t CLAP_ABI factoryGetPluginCount(const clap_plugin_factory_t*)
{
    return 1;
}

// Creado por Israel Torres
// El día 26/11/2026 20:08
// alientostd@gmail.com
static const clap_plugin_descriptor_t* CLAP_ABI factoryGetPluginDescriptor(
    const clap_plugin_factory_t*, uint32_t index)
{
    return (index == 0) ? &kPluginDescriptor : nullptr;
}

// Creado por Israel Torres
// El día 26/11/2026 20:08
// alientostd@gmail.com
static const clap_plugin_t* CLAP_ABI factoryCreatePlugin(const clap_plugin_factory_t*,
                                                         const clap_host_t*,
                                                         const char* pluginId)
{
    if (pluginId == nullptr || std::strcmp(pluginId, kPluginId) != 0)
        return nullptr;

    Studio76TurboCLAP* plugin = new Studio76TurboCLAP();
    return plugin->clapPlugin();
}

// Creado por Israel Torres
// El día 26/11/2026 20:08
// alientostd@gmail.com
static const clap_plugin_factory_t kPluginFactory = {factoryGetPluginCount,
                                                     factoryGetPluginDescriptor,
                                                     factoryCreatePlugin};

// Creado por Israel Torres
// El día 26/11/2026 20:08
// alientostd@gmail.com
static bool CLAP_ABI entryInit(const char*)
{
    return true;
}

// Creado por Israel Torres
// El día 26/11/2026 20:08
// alientostd@gmail.com
static void CLAP_ABI entryDeinit()
{
}

// Creado por Israel Torres
// El día 26/11/2026 20:08
// alientostd@gmail.com
static const void* CLAP_ABI entryGetFactory(const char* factoryId)
{
    if (factoryId == nullptr)
        return nullptr;
    if (std::strcmp(factoryId, CLAP_PLUGIN_FACTORY_ID) != 0)
        return nullptr;
    return &kPluginFactory;
}

} // namespace alientos

// Creado por Israel Torres
// El día 26/11/2026 20:08
// alientostd@gmail.com
extern "C" CLAP_EXPORT const clap_plugin_entry_t clap_entry = {CLAP_VERSION_INIT,
                                                               alientos::entryInit,
                                                               alientos::entryDeinit,
                                                               alientos::entryGetFactory};
