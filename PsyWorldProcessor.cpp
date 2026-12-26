#include "PsyWorldProcessor.h"
#include "PsyWorldEditor.h"

using namespace juce;

namespace
{
using Layout = AudioProcessorValueTreeState::ParameterLayout;
using StrFn  = std::function<String (float, int)>;

String fmtPct (float v, int) { return String (roundToInt (v * 100.0f)) + "%"; }
String fmtDb (float v, int)  { return String (v, 1) + " dB"; }
String fmtSt (float v, int)  { const float r = std::round (v * 10.0f) / 10.0f; return (r > 0 ? "+" : "") + String (r, 1) + " st"; }
String fmtMs (float v, int)  { return v >= 1999.0f ? "Full" : (v < 1000.0f ? String (roundToInt (v)) + " ms" : String (v / 1000.0f, 2) + " s"); }
String fmtS (float v, int)   { return String (v, 1) + " s"; }

StringArray arr (const char* const* names, int n) { StringArray a; for (int i = 0; i < n; ++i) a.add (names[i]); return a; }

void addF (Layout& l, const char* id, const char* name, float lo, float hi, float def, StrFn fn, float centre = 0.0f)
{
    NormalisableRange<float> r (lo, hi);
    if (centre > lo && centre < hi) r.setSkewForCentre (centre);
    l.add (std::make_unique<AudioParameterFloat> (ParameterID { id, 1 }, name, r, def, AudioParameterFloatAttributes().withStringFromValueFunction (fn)));
}
void addI (Layout& l, const char* id, const char* name, int lo, int hi, int def)
{
    l.add (std::make_unique<AudioParameterInt> (ParameterID { id, 1 }, name, lo, hi, def));
}
void addC (Layout& l, const char* id, const char* name, const StringArray& c, int def)
{
    l.add (std::make_unique<AudioParameterChoice> (ParameterID { id, 1 }, name, c, def));
}
void addB (Layout& l, const char* id, const char* name, bool def)
{
    l.add (std::make_unique<AudioParameterBool> (ParameterID { id, 1 }, name, def));
}
} // namespace

AudioProcessorValueTreeState::ParameterLayout PsyWorldProcessor::createLayout()
{
    using namespace pw;
    Layout l;
    StringArray countries;
    for (auto& c : getCountries()) countries.add (c.name);

    // WORLD
    addC (l, "country",  "Country", countries, 0);
    addI (l, "rhythm",   "Rhythm", 0, 3, 0);
    addC (l, "fit",      "Fit", arr (kFitNames, 5), 0);
    addI (l, "rotate",   "Rotate", -16, 16, 0);
    addF (l, "density",  "Density", 0.0f, 1.0f, 0.5f, fmtPct);
    addF (l, "accent",   "Accent", 0.0f, 1.0f, 0.7f, fmtPct);
    addF (l, "feel",     "Culture Feel", 0.0f, 1.5f, 1.0f, fmtPct);
    addF (l, "swing",    "Extra Swing", 0.0f, 0.6f, 0.0f, fmtPct);
    addF (l, "humanize", "Humanize", 0.0f, 1.0f, 0.15f, fmtPct);
    addC (l, "euMode",   "Euclid Mode", arr (kEuModes, 4), 0);
    addI (l, "euK",      "Euclid Hits", 0, 16, 5);
    addI (l, "euN",      "Euclid Steps", 1, 16, 16);
    addI (l, "euRot",    "Euclid Rotate", 0, 15, 0);
    // SUONO
    addF (l, "tune",     "Tune", -24.0f, 24.0f, 0.0f, fmtSt);
    addF (l, "pitchRange","Pitch Lane Range", 0.0f, 24.0f, 12.0f, fmtSt);
    addF (l, "decay",    "Decay", 10.0f, 2000.0f, 2000.0f, fmtMs, 300.0f);
    addB (l, "choke",    "Choke", false);
    addC (l, "capLen",   "Capture Length", arr (kCapNames, 5), 0);
    addF (l, "threshold","Capture Threshold", -60.0f, 0.0f, -30.0f, fmtDb);
    addB (l, "hold",     "Hold Sample", false);
    addB (l, "gate",     "Follow Input", true);
    addF (l, "monitor",  "Input Monitor", 0.0f, 1.0f, 0.0f, fmtPct);
    // SEQ
    addI (l, "seed",     "Seed", 0, 999, 1);
    addC (l, "lock",     "Lock", arr (kLockNames, 5), 0);
    addF (l, "evolve",   "Evolve", 0.0f, 1.0f, 0.0f, fmtPct);
    addF (l, "randAmt",  "Random Amount", 0.0f, 1.0f, 1.0f, fmtPct);
    // GLITCH
    addF (l, "glitch",   "Glitch", 0.0f, 1.0f, 0.0f, fmtPct);
    addC (l, "stutDiv",  "Stutter Rate", arr (kStutNames, 4), 1);
    addF (l, "crushBits","Crush Bits", 2.0f, 16.0f, 16.0f, [] (float v, int) { return String (v, 1) + " bit"; });
    addF (l, "crushDs",  "Downsample", 1.0f, 32.0f, 1.0f, [] (float v, int) { return String (roundToInt (v)) + "x"; }, 4.0f);
    addF (l, "crushMix", "Crush Mix", 0.0f, 1.0f, 0.0f, fmtPct);
    addF (l, "cutProb",  "Cut Chance", 0.0f, 1.0f, 0.0f, fmtPct);
    addC (l, "cutDiv",   "Cut Slice", arr (kCutNames, 3), 1);
    addF (l, "cutRev",   "Cut Reverse", 0.0f, 1.0f, 0.3f, fmtPct);
    addB (l, "loopHold", "Loop Hold", false);
    addC (l, "loopLen",  "Loop Length", arr (kLoopNames, 7), 2);
    // SPACE
    addF (l, "revSend",  "Reverb Send", 0.0f, 1.0f, 0.15f, fmtPct);
    addF (l, "revSize",  "Reverb Size", 0.0f, 1.0f, 0.6f, fmtPct);
    addF (l, "revDecay", "Reverb Decay", 0.2f, 12.0f, 2.0f, fmtS, 2.0f);
    addF (l, "revDamp",  "Reverb Damp", 0.0f, 1.0f, 0.4f, fmtPct);
    addF (l, "revPre",   "Reverb Predelay", 0.0f, 200.0f, 10.0f, [] (float v, int) { return String (roundToInt (v)) + " ms"; }, 40.0f);
    addF (l, "dlySend",  "Delay Send", 0.0f, 1.0f, 0.0f, fmtPct);
    addC (l, "dlyDiv",   "Delay Time", arr (kDlyNames, 6), 2);
    addF (l, "dlyFb",    "Delay Feedback", 0.0f, 0.9f, 0.4f, fmtPct);
    addF (l, "dlyTone",  "Delay Tone", 0.0f, 1.0f, 0.5f, fmtPct);
    // MASTER
    addF (l, "filter",   "DJ Filter", -1.0f, 1.0f, 0.0f, [] (float v, int) { return std::abs (v) < 0.01f ? "Off" : (v < 0 ? "LP " : "HP ") + String (roundToInt (std::abs (v) * 100.0f)) + "%"; });
    addF (l, "filterReso","Filter Reso", 0.0f, 1.0f, 0.2f, fmtPct);
    addF (l, "drive",    "Drive", 0.0f, 1.0f, 0.0f, fmtPct);
    addF (l, "outDb",    "Output", -24.0f, 6.0f, 0.0f, fmtDb);
    addB (l, "limiter",  "Safe Limiter", true);
    return l;
}

PsyWorldProcessor::PsyWorldProcessor()
    : AudioProcessor (BusesProperties()
                          .withInput ("Input", AudioChannelSet::stereo(), true)
                          .withOutput ("Output", AudioChannelSet::stereo(), true)),
      apvts (*this, nullptr, "PARAMS", createLayout())
{
}

bool PsyWorldProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
    const auto out = layouts.getMainOutputChannelSet();
    if (out != AudioChannelSet::stereo() && out != AudioChannelSet::mono()) return false;
    return layouts.getMainInputChannelSet() == out;
}

void PsyWorldProcessor::prepareToPlay (double sampleRate, int)
{
    currentSampleRate = sampleRate;
    engine.prepare (sampleRate);
    setLatencySamples (engine.latency());
}

void PsyWorldProcessor::readParams()
{
    auto v  = [this] (const char* id) { return apvts.getRawParameterValue (id)->load(); };
    auto iv = [&] (const char* id) { return (int) std::lround (v (id)); };
    auto bv = [&] (const char* id) { return v (id) > 0.5f; };
    auto& p = params;
    p.country = iv ("country"); p.rhythm = iv ("rhythm"); p.fit = iv ("fit"); p.rotate = iv ("rotate");
    p.density = v ("density"); p.accent = v ("accent"); p.feel = v ("feel"); p.swing = v ("swing"); p.humanize = v ("humanize");
    p.euMode = iv ("euMode"); p.euK = iv ("euK"); p.euN = iv ("euN"); p.euRot = iv ("euRot");
    p.tune = v ("tune"); p.pitchRange = v ("pitchRange"); p.decayMs = v ("decay"); p.choke = bv ("choke");
    p.capLen = iv ("capLen"); p.thresholdDb = v ("threshold"); p.hold = bv ("hold"); p.gate = bv ("gate"); p.monitor = v ("monitor");
    p.seed = iv ("seed"); p.lock = iv ("lock"); p.evolve = v ("evolve"); p.randAmt = v ("randAmt");
    p.glitch = v ("glitch"); p.stutDiv = iv ("stutDiv"); p.crushBits = v ("crushBits"); p.crushDs = v ("crushDs"); p.crushMix = v ("crushMix");
    p.cutProb = v ("cutProb"); p.cutDiv = iv ("cutDiv"); p.cutRev = v ("cutRev"); p.loopHold = bv ("loopHold"); p.loopLen = iv ("loopLen");
    p.revSend = v ("revSend"); p.revSize = v ("revSize"); p.revDecay = v ("revDecay"); p.revDamp = v ("revDamp"); p.revPre = v ("revPre");
    p.dlySend = v ("dlySend"); p.dlyDiv = iv ("dlyDiv"); p.dlyFb = v ("dlyFb"); p.dlyTone = v ("dlyTone");
    p.filter = v ("filter"); p.filterReso = v ("filterReso"); p.drive = v ("drive"); p.outDb = v ("outDb"); p.limiter = bv ("limiter");
}

void PsyWorldProcessor::processBlock (AudioBuffer<float>& buffer, MidiBuffer&)
{
    ScopedNoDenormals noDenormals;
    readParams();
    double bpm = lastBpm, ppq = 0.0;
    bool playing = false;
    if (auto* ph = getPlayHead())
        if (auto pos = ph->getPosition())
        {
            if (auto b = pos->getBpm()) bpm = *b;
            if (auto q = pos->getPpqPosition()) ppq = *q;
            playing = pos->getIsPlaying();
        }
    lastBpm = bpm;
    const int n = buffer.getNumSamples();
    float* L = buffer.getWritePointer (0);
    if (buffer.getNumChannels() > 1) engine.process (L, buffer.getWritePointer (1), n, params, bpm, ppq, playing);
    else
    {
        tmpR.assign (L, L + n);
        engine.process (L, tmpR.data(), n, params, bpm, ppq, playing);
        for (int i = 0; i < n; ++i) L[i] = 0.5f * (L[i] + tmpR[(size_t) i]);
    }
}

//==============================================================================
void PsyWorldProcessor::setParam (const String& id, float realValue)
{
    if (auto* prm = apvts.getParameter (id))
    {
        prm->beginChangeGesture();
        prm->setValueNotifyingHost (prm->convertTo0to1 (realValue));
        prm->endChangeGesture();
    }
}
int PsyWorldProcessor::currentCountry() const
{
    return jlimit (0, (int) pw::getCountries().size() - 1, (int) std::lround (apvts.getRawParameterValue ("country")->load()));
}
int PsyWorldProcessor::currentRhythm() const
{
    const auto& c = pw::getCountries()[(size_t) currentCountry()];
    return jlimit (0, (int) c.rhythms.size() - 1, (int) std::lround (apvts.getRawParameterValue ("rhythm")->load()));
}

void PsyWorldProcessor::randomizeLane (int l)
{
    using namespace pw;
    for (int s = 0; s < kLaneSteps; ++s)
    {
        float v;
        switch (l)
        {
            case lnReverse: case lnGlitch: v = random.nextFloat() < 0.25f ? random.nextFloat() : 0.0f; break;
            case lnRatchet: v = random.nextFloat() < 0.3f ? (float) (1 + random.nextInt (5)) / 5.0f : 0.0f; break;
            case lnVel:     v = 0.4f + 0.6f * random.nextFloat(); break;
            case lnSpace:   v = random.nextFloat() < 0.3f ? random.nextFloat() : 0.0f; break;
            case lnStart:   v = random.nextFloat() < 0.4f ? random.nextFloat() * 0.7f : 0.0f; break;
            case lnPitch:   v = 0.5f + (random.nextFloat() < 0.5f ? 0.0f : (random.nextFloat() - 0.5f) * 0.8f); break;
            default:        v = random.nextFloat(); break;
        }
        engine.laneV[l][s].store (v);
    }
    engine.laneMode[l].store (1);
}

void PsyWorldProcessor::resetLane (int l)
{
    for (int s = 0; s < pw::kLaneSteps; ++s) engine.laneV[l][s].store (pw::kLaneDefault[l]);
    engine.laneLen[l].store (16);
    engine.laneRnd[l].store (0.0f);
    engine.laneMode[l].store (1);
}

void PsyWorldProcessor::getStateInformation (MemoryBlock& destData)
{
    auto state = apvts.copyState();
    for (int l = 0; l < pw::kNumLanes; ++l)
    {
        StringArray vals;
        for (int s = 0; s < pw::kLaneSteps; ++s) vals.add (String (engine.laneV[l][s].load(), 4));
        state.setProperty ("lane" + String (l), vals.joinIntoString (","), nullptr);
        state.setProperty ("laneLen" + String (l), engine.laneLen[l].load(), nullptr);
        state.setProperty ("laneMode" + String (l), engine.laneMode[l].load(), nullptr);
        state.setProperty ("laneRnd" + String (l), engine.laneRnd[l].load(), nullptr);
    }
    if (auto xml = state.createXml()) copyXmlToBinary (*xml, destData);
}

void PsyWorldProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    if (auto xml = getXmlFromBinary (data, sizeInBytes))
        if (xml->hasTagName (apvts.state.getType()))
        {
            auto vt = ValueTree::fromXml (*xml);
            for (int l = 0; l < pw::kNumLanes; ++l)
            {
                const auto str = vt.getProperty ("lane" + String (l)).toString();
                if (str.isNotEmpty())
                {
                    StringArray vals; vals.addTokens (str, ",", "");
                    for (int s = 0; s < pw::kLaneSteps && s < vals.size(); ++s)
                        engine.laneV[l][s].store (jlimit (0.0f, 1.0f, vals[s].getFloatValue()));
                }
                engine.laneLen[l].store (jlimit (1, 16, (int) vt.getProperty ("laneLen" + String (l), 16)));
                engine.laneMode[l].store (jlimit (0, 3, (int) vt.getProperty ("laneMode" + String (l), 1)));
                engine.laneRnd[l].store (jlimit (0.0f, 1.0f, (float) vt.getProperty ("laneRnd" + String (l), 0.0f)));
            }
            apvts.replaceState (vt);
        }
}

AudioProcessorEditor* PsyWorldProcessor::createEditor() { return new PsyWorldEditor (*this); }
AudioProcessor* JUCE_CALLTYPE createPluginFilter() { return new PsyWorldProcessor(); }
