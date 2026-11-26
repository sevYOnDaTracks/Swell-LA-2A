#include "OptoProcessor.h"
#include "OptoEditor.h"

using namespace juce;

OptoProcessor::Layout OptoProcessor::createLayout()
{
    Layout l;
    auto dial = AudioParameterFloatAttributes().withStringFromValueFunction ([] (float v, int) { return String (v, 1); });
    l.add (std::make_unique<AudioParameterFloat> (ParameterID { "peak", 1 }, "Peak Reduction", NormalisableRange<float> (0.0f, 100.0f, 0.1f), 30.0f, dial));
    l.add (std::make_unique<AudioParameterFloat> (ParameterID { "gain", 1 }, "Gain", NormalisableRange<float> (0.0f, 100.0f, 0.1f), 40.0f,
                                                  AudioParameterFloatAttributes().withStringFromValueFunction ([] (float v, int)
                                                  { const float db = (v - 40.0f) * 0.6f; return String (v, 1) + "  (" + (db > 0 ? "+" : "") + String (db, 1) + " dB)"; })));
    l.add (std::make_unique<AudioParameterChoice> (ParameterID { "mode", 1 }, "Mode", StringArray { "Compress", "Limit" }, 0));
    l.add (std::make_unique<AudioParameterFloat> (ParameterID { "emphasis", 1 }, "HF Emphasis", NormalisableRange<float> (0.0f, 100.0f, 0.1f), 0.0f, dial));
    l.add (std::make_unique<AudioParameterChoice> (ParameterID { "meter", 1 }, "Meter", StringArray { "Gain Reduction", "+10", "+4" }, 0));
    addCommonParameters (l);
    return l;
}

OptoProcessor::OptoProcessor() : AnalogProcessorBase (createLayout())
{
    peak = apvts.getRawParameterValue ("peak");
    gain = apvts.getRawParameterValue ("gain");
    mode = apvts.getRawParameterValue ("mode");
    emphasis = apvts.getRawParameterValue ("emphasis");
}

// Presets d'usine, calculés et vérifiés par Tests/PresetTest.cpp (même niveau en sortie, réduction visée,
// nivellement mesuré) pour des pistes qui culminent vers -6 dBFS. Mode : 0 = Compress, 1 = Limit. Gain 40 = niveau inchangé (6 points = 3,6 dB).
const std::vector<OptoProcessor::FactoryPreset>& OptoProcessor::factoryPresets() const
{
    static const std::vector<FactoryPreset> list {
        { "Init",        "Default",               {} },
        { "Vocals", "Vocal Leveling", { { "peak", 74 }, { "gain", 49 }, { "mode", 0 }, { "emphasis", 20 } } },
        { "Vocals", "Vocal Silk", { { "peak", 64 }, { "gain", 46 }, { "mode", 0 }, { "emphasis", 40 } } },
        { "Vocals", "Vocal Upfront", { { "peak", 76 }, { "gain", 55 }, { "mode", 1 }, { "emphasis", 30 } } },
        { "Vocals", "De-Ess Leveler", { { "peak", 68 }, { "gain", 49 }, { "mode", 0 }, { "emphasis", 90 } } },
        { "Vocals", "Vocal Parallel Thick", { { "peak", 92 }, { "gain", 60 }, { "mode", 1 }, { "emphasis", 20 }, { "mix", 45 } } },
        { "Drums", "Drum Bus Glue", { { "peak", 62 }, { "gain", 47 }, { "mode", 0 }, { "emphasis", 0 } } },
        { "Drums", "Overheads Even", { { "peak", 58 }, { "gain", 45 }, { "mode", 0 }, { "emphasis", 25 } } },
        { "Bass", "Bass DI Smooth", { { "peak", 69 }, { "gain", 49 }, { "mode", 0 }, { "emphasis", 0 } } },
        { "Bass", "Bass Limit", { { "peak", 71 }, { "gain", 55 }, { "mode", 1 }, { "emphasis", 0 } } },
        { "Bass", "808 Leveler", { { "peak", 64 }, { "gain", 49 }, { "mode", 0 }, { "emphasis", 0 } } },
        { "Instruments", "Acoustic Guitar", { { "peak", 76 }, { "gain", 49 }, { "mode", 0 }, { "emphasis", 10 } } },
        { "Instruments", "Electric Sustain", { { "peak", 93 }, { "gain", 56 }, { "mode", 0 }, { "emphasis", 0 } } },
        { "Instruments", "Piano Even", { { "peak", 71 }, { "gain", 47 }, { "mode", 0 }, { "emphasis", 15 } } },
        { "Instruments", "Strings & Pads", { { "peak", 74 }, { "gain", 47 }, { "mode", 0 }, { "emphasis", 0 } } },
        { "Bus", "Mix Bus Gentle", { { "peak", 61 }, { "gain", 43 }, { "mode", 0 }, { "emphasis", 0 } } },
    };
    return list;
}

float OptoProcessor::processEngine (dsp::AudioBlock<float>& block)
{
    engine.setParameters (peak->load(), gain->load(), mode->load() > 0.5f, emphasis->load());
    return engine.process (block);
}

AudioProcessorEditor* OptoProcessor::createEditor() { return swell::LicenceGuard::attach (new OptoEditor (*this)); }

AudioProcessor* JUCE_CALLTYPE createPluginFilter() { return new OptoProcessor(); }
