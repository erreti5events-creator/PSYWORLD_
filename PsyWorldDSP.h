#pragma once
// PsyWorld - motore DSP (header-only, senza JUCE)
// Cattura il colpo in ingresso, lo risuona con ritmi del mondo + sequencer di parametri + glitch e spazio.
#include <cmath>
#include <cstdint>
#include <vector>
#include <algorithm>
#include <atomic>
#include <cstring>
#include "PsyWorldRhythms.h"

namespace pw
{
constexpr float kPi = 3.14159265358979f;
inline float clampf (float x, float lo, float hi) { return x < lo ? lo : (x > hi ? hi : x); }
inline float fastTanh (float x) { x = clampf (x, -3.0f, 3.0f); const float x2 = x * x; return x * (27.0f + x2) / (27.0f + 9.0f * x2); }

inline uint32_t hash32 (uint32_t a, uint32_t b, uint32_t c = 0x51ED27u)
{
    uint32_t h = a * 0x9E3779B1u ^ (b + 0x7F4A7C15u) * 0x85EBCA77u ^ c * 0xC2B2AE3Du;
    h ^= h >> 15; h *= 0x2c1b3c6du; h ^= h >> 12; h *= 0x297a2d39u; h ^= h >> 15;
    return h;
}
inline float hashF (uint32_t a, uint32_t b, uint32_t c = 0x51ED27u) { return (float) (hash32 (a, b, c) >> 8) * (1.0f / 16777216.0f); }

struct Rng
{
    uint32_t s = 0xC0FFEEu;
    float uni() { s ^= s << 13; s ^= s >> 17; s ^= s << 5; return (float) (s >> 8) * (1.0f / 16777216.0f); }
};

// ------------------------------------------------------------------ lane dello step sequencer
enum Lane { lnPitch = 0, lnVel, lnDecay, lnCutoff, lnPan, lnReverse, lnRatchet, lnStart, lnGlitch, lnSpace, kNumLanes };
static const char* const kLaneNames[kNumLanes] = { "Pitch", "Velocity", "Decay", "Cutoff", "Pan", "Reverse", "Ratchet", "Slice Start", "Glitch", "Space" };
static const float kLaneDefault[kNumLanes] = { 0.5f, 1.0f, 1.0f, 1.0f, 0.5f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f };
static const char* const kLaneModes[] = { "Off", "Step", "Random", "Drunk" };
constexpr int kLaneSteps = 16;
static const int kRatchets[6] = { 1, 2, 3, 4, 6, 8 };

static const char* const kFitNames[]  = { "Native", "Fit 1 Bar", "Fit 2 Bars", "Half Time", "Double Time" };
static const char* const kCapNames[]  = { "Auto", "1/16", "1/8", "1/4", "1/2" };
static const double      kCapBeats[]  = { 0.0, 0.25, 0.5, 1.0, 2.0 };
static const char* const kLockNames[] = { "Off", "1 Bar", "2 Bars", "4 Bars", "8 Bars" };
static const double      kLockBeats[] = { 0.0, 4.0, 8.0, 16.0, 32.0 };
static const char* const kStutNames[] = { "1/64", "1/128", "1/256", "1/512" };
static const double      kStutBeats[] = { 1.0 / 16.0, 1.0 / 32.0, 1.0 / 64.0, 1.0 / 128.0 };
static const char* const kCutNames[]  = { "1/8", "1/16", "1/32" };
static const double      kCutBeats[]  = { 0.5, 0.25, 0.125 };
static const char* const kLoopNames[] = { "1/16", "1/8", "1/4", "1/2", "1 Beat", "2 Beats", "1 Bar" };
static const double      kLoopBeats[] = { 0.25, 0.5, 1.0, 2.0, 1.0, 2.0, 4.0 };
static const char* const kDlyNames[]  = { "1/4", "1/8", "1/8D", "1/16", "1/8T", "1/16T" };
static const double      kDlyBeats[]  = { 1.0, 0.5, 0.75, 0.25, 1.0 / 3.0, 1.0 / 6.0 };
static const char* const kEuModes[]   = { "Off", "Add", "Replace", "Mask" };

struct Params
{
    // world
    int country = 0, rhythm = 0, fit = 0, rotate = 0;
    float density = 0.5f, accent = 0.7f, feel = 1.0f, swing = 0.0f, humanize = 0.15f;
    int euMode = 0, euK = 5, euN = 16, euRot = 0;
    // suono
    float tune = 0, pitchRange = 12, decayMs = 2000; bool choke = false;
    int capLen = 0; float thresholdDb = -30; bool hold = false, gate = true; float monitor = 0;
    // sequencer
    int seed = 1, lock = 0; float evolve = 0, randAmt = 1;
    // glitch
    float glitch = 0; int stutDiv = 1; float crushBits = 16, crushDs = 1, crushMix = 0;
    float cutProb = 0; int cutDiv = 1; float cutRev = 0.3f; bool loopHold = false; int loopLen = 2;
    // spazio
    float revSend = 0.15f, revSize = 0.6f, revDecay = 2.0f, revDamp = 0.4f, revPre = 10;
    float dlySend = 0; int dlyDiv = 2; float dlyFb = 0.4f, dlyTone = 0.5f;
    // master
    float filter = 0, filterReso = 0.2f, drive = 0, outDb = 0; bool limiter = true;
};

struct SVF
{
    float ic1 = 0, ic2 = 0;
    void reset() { ic1 = ic2 = 0; }
    float process (float x, float g, float k, int type)
    {
        const float a1 = 1.0f / (1.0f + g * (g + k)), a2 = g * a1, a3 = g * a2;
        const float v3 = x - ic2, v1 = a1 * ic1 + a2 * v3, v2 = ic2 + a2 * ic1 + a3 * v3;
        ic1 = 2.0f * v1 - ic1; ic2 = 2.0f * v2 - ic2;
        return type == 0 ? v2 : (type == 1 ? x - k * v1 - v2 : v1 * k);
    }
};

struct Limiter
{
    std::vector<float> dl[2];
    int la = 64, w = 0;
    float gain = 1, atkC = 0, relC = 0;
    void prepare (double sr)
    {
        la = std::max (8, (int) std::ceil (0.0015 * sr));
        for (auto& d : dl) d.assign ((size_t) la, 0.0f);
        w = 0; gain = 1;
        atkC = std::exp (-1.0f / (0.2f * (float) la));
        relC = std::exp (-1.0f / (0.08f * (float) sr));
    }
    void process (float& l, float& r, bool on, float ceiling)
    {
        const float oL = dl[0][(size_t) w], oR = dl[1][(size_t) w];
        dl[0][(size_t) w] = l; dl[1][(size_t) w] = r;
        w = (w + 1) % la;
        if (! on) { l = oL; r = oR; gain = 1; return; }
        float peak = 0;
        for (int i = 0; i < la; ++i) peak = std::max (peak, std::max (std::fabs (dl[0][(size_t) i]), std::fabs (dl[1][(size_t) i])));
        const float t = peak > ceiling ? ceiling / peak : 1.0f;
        gain = t < gain ? t + (gain - t) * atkC : t + (gain - t) * relC;
        l = clampf (oL * gain, -ceiling, ceiling);
        r = clampf (oR * gain, -ceiling, ceiling);
    }
};

// riverbero FDN a 8 linee (send)
struct Reverb
{
    std::vector<float> line[8], pre, ap[4];
    int len[8] {}, pos[8] {}, apLen[4] {}, apPos[4] {}, preW = 0;
    float lp[8] {}, g[8] {};
    double sr = 48000;
    float curSize = -1;
    void prepare (double s)
    {
        sr = s;
        for (auto& l : line) l.assign ((size_t) (0.25 * sr) + 8, 0.0f);
        pre.assign ((size_t) (0.26 * sr) + 8, 0.0f);
        const int apBase[4] = { 142, 107, 379, 277 };
        for (int i = 0; i < 4; ++i) { apLen[i] = (int) (apBase[i] * sr / 44100.0); ap[i].assign ((size_t) apLen[i] + 1, 0.0f); apPos[i] = 0; }
        std::fill (std::begin (lp), std::end (lp), 0.0f);
        std::fill (std::begin (pos), std::end (pos), 0);
        preW = 0; curSize = -1;
    }
    void process (float inL, float inR, const Params& p, float& oL, float& oR)
    {
        static const float base[8] = { 29.7f, 37.1f, 41.1f, 43.7f, 53.0f, 59.9f, 67.7f, 73.6f };
        const float size = 0.35f + 1.3f * p.revSize;
        if (std::fabs (size - curSize) > 1e-4f)
        {
            curSize = size;
            for (int i = 0; i < 8; ++i) len[i] = std::min ((int) line[i].size() - 2, (int) (base[i] * 0.001f * size * (float) sr));
        }
        for (int i = 0; i < 8; ++i) g[i] = std::pow (10.0f, -3.0f * (float) len[i] / (std::max (0.1f, p.revDecay) * (float) sr));
        // predelay
        const int pd = std::clamp ((int) (p.revPre * 0.001f * (float) sr), 0, (int) pre.size() - 2);
        pre[(size_t) preW] = 0.5f * (inL + inR);
        float x = pre[(size_t) ((preW - pd + (int) pre.size()) % (int) pre.size())];
        preW = (preW + 1) % (int) pre.size();
        // diffusione
        for (int i = 0; i < 4; ++i)
        {
            const float d = ap[i][(size_t) apPos[i]];
            const float y = -0.6f * x + d;
            ap[i][(size_t) apPos[i]] = x + 0.6f * y;
            apPos[i] = (apPos[i] + 1) % apLen[i];
            x = y;
        }
        float o[8];
        for (int i = 0; i < 8; ++i)
        {
            const int rp = (pos[i] - len[i] + (int) line[i].size()) % (int) line[i].size();
            o[i] = line[i][(size_t) rp];
            lp[i] = o[i] + (0.05f + 0.9f * p.revDamp) * (lp[i] - o[i]);
        }
        // Hadamard 8x8 (normalizzata)
        float h[8];
        for (int i = 0; i < 8; ++i) h[i] = lp[i];
        for (int s = 1; s < 8; s <<= 1)
            for (int i = 0; i < 8; i += s << 1)
                for (int j = i; j < i + s; ++j) { const float a = h[j], b = h[j + s]; h[j] = a + b; h[j + s] = a - b; }
        const float nrm = 0.35355339f;
        for (int i = 0; i < 8; ++i)
        {
            const float in = (i & 1) ? -x : x;
            line[i][(size_t) pos[i]] = in + h[i] * nrm * g[i];
            pos[i] = (pos[i] + 1) % (int) line[i].size();
        }
        oL = (o[0] + o[2] + o[4] + o[6]) * 0.35f;
        oR = (o[1] + o[3] + o[5] + o[7]) * 0.35f;
    }
};

struct Event
{
    int64_t time = 0;
    float vel = 1, pitch = 0, decay = 1, cutoff = 1, pan = 0, start = 0, send = 0;
    bool rev = false, glitch = false;
};

struct Voice
{
    bool on = false, kill = false, rev = false, glitch = false, filt = false;
    int buf = 0;
    double pos = 0, rate = 1, startPos = 0, travel = 0, gLen = 1;
    float vel = 1, panL = 1, panR = 1, env = 1, envC = 1, fade = 0, send = 0, g = 1;
    float hold[2] {}; int holdCnt = 0;
    int64_t born = 0;
    SVF f[2];
};

//==============================================================================
class Engine
{
public:
    // lane (modificate dalla GUI)
    std::atomic<float> laneV[kNumLanes][kLaneSteps];
    std::atomic<int> laneLen[kNumLanes], laneMode[kNumLanes];
    std::atomic<float> laneRnd[kNumLanes];

    // grafica
    static constexpr int kScopeSize = 1 << 16;
    std::vector<float> scope;
    std::atomic<int> scopeWrite { 0 };
    std::atomic<int> vizStep { 0 }, vizSteps { 16 }, vizGrid { 0 }, vizHitCount { 0 }, vizHitStep { -1 };
    std::atomic<int> sampleVersion { 0 };
    std::atomic<bool> hasSampleFlag { false };
    std::atomic<float> inputLevel { 0.0f };
    float thumb[256] {};
    std::atomic<double> vizPpq { 0.0 };

    Engine()
    {
        for (int l = 0; l < kNumLanes; ++l)
        {
            for (auto& v : laneV[l]) v.store (kLaneDefault[l]);
            laneLen[l].store (16); laneMode[l].store (1); laneRnd[l].store (0.0f);
        }
        scope.assign ((size_t) kScopeSize, 0.0f);
    }

    void prepare (double sampleRate)
    {
        sr = sampleRate;
        int need = 1;
        while (need < (int) (sr * 4.0)) need <<= 1;
        for (auto& r : ring) r.assign ((size_t) need, 0.0f);
        rmask = need - 1;
        const int maxS = (int) (sr * 2.5);
        for (auto& b : smp) for (auto& c : b) c.assign ((size_t) maxS, 0.0f);
        smpLen[0] = smpLen[1] = 0; active = 0; hasSample = false;
        int hneed = 1;
        while (hneed < (int) (sr * 10.0)) hneed <<= 1;
        for (auto& h : hist) h.assign ((size_t) hneed, 0.0f);
        hmask = hneed - 1;
        for (auto& d : dly) d.assign ((size_t) (sr * 2.0) + 8, 0.0f);
        dw = 0;
        reverb.prepare (sr);
        limiter.prepare (sr);
        for (auto& v : voices) v = Voice {};
        nEvents = 0;
        now = 0; ppq = 0; lastIdx = INT64_MIN; lastEuIdx = INT64_MIN; lastGrid = INT64_MIN; lastCut = INT64_MIN;
        env = 0; armed = true; quietCount = 0; capturing = false; lastOnset = INT64_MIN / 2;
        mf[0].reset(); mf[1].reset();
        fS = 0; gS = 1; dlpL = dlpR = 0; crushCnt = 0; crushH[0] = crushH[1] = 0;
        cut = prevCut = CutState {}; cutFade = 1;
        loopActive = false; loopFade = 0;
        std::fill (std::begin (drunk), std::end (drunk), 0.0f);
    }

    int latency() const { return limiter.la; }

    void process (float* L, float* R, int n, const Params& prm, double bpmIn, double hostPpq, bool playing)
    {
        p = prm;
        const double bpm = std::clamp (bpmIn, 30.0, 400.0);
        beatS = 60.0 / bpm * sr;
        if (playing) ppq = hostPpq;

        const auto& countries = getCountries();
        const auto& ctry = countries[(size_t) std::clamp (p.country, 0, (int) countries.size() - 1)];
        const auto& rh = ctry.rhythms[(size_t) std::clamp (p.rhythm, 0, (int) ctry.rhythms.size() - 1)];
        const int N = std::max (1, (int) std::strlen (rh.steps));
        double cycle = rh.beats;
        switch (p.fit) { case 1: cycle = 4.0; break; case 2: cycle = 8.0; break; case 3: cycle *= 2.0; break; case 4: cycle *= 0.5; break; default: break; }
        const double stepBeats = cycle / N;
        vizSteps.store (N);

        const float thr = std::pow (10.0f, p.thresholdDb * 0.05f);
        const float gainT = std::pow (10.0f, p.outDb * 0.05f);
        const float smoothC = std::exp (-1.0f / (0.01f * (float) sr));
        float lvl = 0.0f;
        int sw = scopeWrite.load (std::memory_order_relaxed);

        for (int i = 0; i < n; ++i)
        {
            const float inL = L[i], inR = R[i];
            captureInput (inL, inR, thr);
            lvl = std::max (lvl, std::fabs (inL));

            // seed deterministico per ciclo di lock (con evoluzione)
            updateSeed();

            // --- griglia 1/16 delle lane
            const int64_t grid = (int64_t) std::floor (ppq * 4.0 + 1e-9);
            if (grid != lastGrid) { lastGrid = grid; vizGrid.store ((int) (grid & 0x7fffffff)); }

            // --- passo del ritmo
            const int64_t idx = (int64_t) std::floor (ppq / stepBeats + 1e-9);
            if (idx != lastIdx)
            {
                lastIdx = idx;
                const int k = (int) (((idx % N) + N) % N);
                const int ps = (((k - p.rotate) % N) + N) % N;
                vizStep.store (ps);
                onRhythmStep (rh, ps, idx, stepBeats);
            }
            // --- euclideo (modalita' Add / Replace)
            if (p.euMode == 1 || p.euMode == 2)
            {
                const int en = std::max (1, p.euN);
                const double eb = cycle / en;
                const int64_t ei = (int64_t) std::floor (ppq / eb + 1e-9);
                if (ei != lastEuIdx)
                {
                    lastEuIdx = ei;
                    const int ek = (int) (((ei % en) + en) % en);
                    if (euclidHit (ek, p.euK, en, p.euRot))
                        scheduleHit (p.euMode == 1 ? 0.7f : 0.9f, 0.0f, ei, eb, 0x900u);
                }
            }

            // --- eventi in scadenza
            for (int e = 0; e < nEvents;)
            {
                if (events[e].time <= now) { startVoice (events[e]); events[e] = events[--nEvents]; }
                else ++e;
            }

            // --- voci
            float vl = 0, vr = 0, sendL = 0, sendR = 0;
            for (auto& v : voices)
                if (v.on) renderVoice (v, vl, vr, sendL, sendR);

            // --- cut / loop (breakcore)
            hist[0][(size_t) (now & hmask)] = vl;
            hist[1][(size_t) (now & hmask)] = vr;
            processCut (vl, vr);

            // --- crush
            if (p.crushMix > 0.001f)
            {
                const int ds = std::max (1, (int) p.crushDs);
                if (++crushCnt >= ds) { crushCnt = 0; crushH[0] = vl; crushH[1] = vr; }
                const float q = std::exp2 (std::max (1.0f, p.crushBits) - 1.0f);
                const float cl = std::round (crushH[0] * q) / q, cr = std::round (crushH[1] * q) / q;
                vl += (cl - vl) * p.crushMix; vr += (cr - vr) * p.crushMix;
            }

            // --- filtro DJ
            fS = p.filter + (fS - p.filter) * smoothC;
            if (std::fabs (fS) > 0.01f)
            {
                const bool lpMode = fS < 0;
                const float fc = lpMode ? 20000.0f * std::exp2 (fS * 9.0f) : 20.0f * std::exp2 (fS * 9.5f);
                const float g = std::tan (kPi * clampf (fc, 20.0f, 0.45f * (float) sr) / (float) sr);
                const float kk = 2.0f - 1.8f * p.filterReso;
                vl = mf[0].process (vl, g, kk, lpMode ? 0 : 1);
                vr = mf[1].process (vr, g, kk, lpMode ? 0 : 1);
            }
            // --- drive
            if (p.drive > 0.001f)
            {
                const float g = 1.0f + p.drive * 6.0f, nrm = 1.0f / fastTanh (g);
                vl = fastTanh (vl * g) * nrm; vr = fastTanh (vr * g) * nrm;
            }

            // --- delay ping-pong
            float dl = 0, dr = 0;
            {
                const int size = (int) dly[0].size();
                const int d = std::clamp ((int) (kDlyBeats[std::clamp (p.dlyDiv, 0, 5)] * beatS), 16, size - 2);
                const int rp = (dw - d + size) % size;
                dl = dly[0][(size_t) rp]; dr = dly[1][(size_t) rp];
                const float tone = 0.1f + 0.85f * (1.0f - p.dlyTone);
                dlpL = dl + tone * (dlpL - dl); dlpR = dr + tone * (dlpR - dr);
                dly[0][(size_t) dw] = 0.5f * (vl + vr) * p.dlySend + p.dlyFb * dlpR;
                dly[1][(size_t) dw] = p.dlyFb * dlpL;
                dw = (dw + 1) % size;
            }
            // --- riverbero
            float rl, rr;
            reverb.process (sendL + vl * p.revSend, sendR + vr * p.revSend, p, rl, rr);

            gS = gainT + (gS - gainT) * smoothC;
            float ol = (vl + dl + rl + inL * p.monitor) * gS;
            float orr = (vr + dr + rr + inR * p.monitor) * gS;
            if (! std::isfinite (ol)) ol = 0;
            if (! std::isfinite (orr)) orr = 0;
            limiter.process (ol, orr, p.limiter, 0.966f);
            L[i] = ol; R[i] = orr;

            scope[(size_t) sw] = 0.5f * (ol + orr);
            sw = (sw + 1) & (kScopeSize - 1);
            ++now;
            ppq += 1.0 / beatS;
        }
        scopeWrite.store (sw, std::memory_order_release);
        inputLevel.store (lvl);
        vizPpq.store (ppq);
    }

private:
    // ------------------------------------------------------------------ cattura del colpo
    void captureInput (float inL, float inR, float thr)
    {
        ring[0][(size_t) (now & rmask)] = inL;
        ring[1][(size_t) (now & rmask)] = inR;
        const float a = 0.5f * (std::fabs (inL) + std::fabs (inR));
        env = a > env ? a : env * 0.9995f;
        if (env < thr * 0.5f) { if (++quietCount > (int) (0.02 * sr)) armed = true; }
        else quietCount = 0;

        const bool onset = armed && env > thr;
        if (onset)
        {
            armed = false;
            lastOnset = now;
            if (capturing) finishCapture (now - (int64_t) (0.0015 * sr)); // "Auto": fino al colpo successivo
            if (! p.hold)
            {
                capturing = true;
                capStart = now - (int64_t) (0.0015 * sr); // pre-roll per non perdere l'attacco
                const double cb = kCapBeats[std::clamp (p.capLen, 0, 4)];
                capTarget = cb > 0 ? (int64_t) (cb * beatS) : (int64_t) (sr * 2.4);
            }
        }
        if (capturing && now - capStart >= capTarget) finishCapture (now);
    }

    void finishCapture (int64_t end)
    {
        capturing = false;
        const int maxS = (int) smp[0][0].size();
        const int len = (int) std::clamp<int64_t> (end - capStart, 64, maxS);
        const int nb = 1 - active;
        const int fadeN = std::min (len / 4, (int) (0.004 * sr));
        float peak = 0;
        for (int i = 0; i < len; ++i)
        {
            float g = 1.0f;
            if (i > len - fadeN) g = (float) (len - i) / (float) fadeN;
            for (int c = 0; c < 2; ++c)
            {
                const float v = ring[c][(size_t) ((capStart + i) & rmask)] * g;
                smp[nb][c][(size_t) i] = v;
                peak = std::max (peak, std::fabs (v));
            }
        }
        smpLen[nb] = len;
        active = nb;
        hasSample = peak > 1e-5f;
        hasSampleFlag.store (hasSample);
        for (int t = 0; t < 256; ++t)
        {
            float m = 0;
            const int a = t * len / 256, b = std::max (a + 1, (t + 1) * len / 256);
            for (int i = a; i < b && i < len; ++i) m = std::max (m, std::fabs (smp[nb][0][(size_t) i]));
            thumb[t] = m;
        }
        sampleVersion.fetch_add (1);
    }

    // ------------------------------------------------------------------ random deterministico
    void updateSeed()
    {
        const double lb = kLockBeats[std::clamp (p.lock, 0, 4)];
        locked = lb > 0;
        if (! locked) return;
        const int64_t cyc = (int64_t) std::floor (ppq / lb);
        cycleStartPpq = (double) cyc * lb;
        effSeed = (uint32_t) p.seed * 2654435761u + 17u;
        if (p.evolve > 0 && hashF (effSeed, (uint32_t) cyc, 999u) < p.evolve)
            effSeed = hash32 (effSeed, (uint32_t) cyc, 4242u);
    }
    float rnd (uint32_t salt)
    {
        if (! locked) return rng.uni();
        const uint32_t tick = (uint32_t) std::floor ((ppq - cycleStartPpq) * 96.0 + 1e-6);
        return hashF (effSeed, tick, salt);
    }

    float laneValue (int l, int64_t grid)
    {
        const int len = std::clamp (laneLen[l].load(), 1, kLaneSteps);
        const int mode = laneMode[l].load();
        if (mode == 0) return kLaneDefault[l];
        const float base = laneV[l][(int) (((grid % len) + len) % len)].load();
        const float amt = laneRnd[l].load() * p.randAmt;
        if (mode == 2) return clampf (base + amt * (rnd (100u + (uint32_t) l) - 0.5f) * 2.0f, 0.0f, 1.0f);
        if (mode == 3)
        {
            drunk[l] = clampf (drunk[l] * 0.92f + amt * (rnd (200u + (uint32_t) l) - 0.5f) * 0.5f, -1.0f, 1.0f);
            return clampf (base + drunk[l], 0.0f, 1.0f);
        }
        return base;
    }

    static bool euclidHit (int i, int k, int n, int rot)
    {
        if (k <= 0) return false;
        if (k >= n) return true;
        const int j = (((i + rot) % n) + n) % n;
        return (j * k) % n < k;
    }

    // ------------------------------------------------------------------ ritmo
    void onRhythmStep (const Rhythm& rh, int ps, int64_t idx, double stepBeats)
    {
        if (p.euMode == 2) return; // Replace: suona solo l'euclideo
        const char ch = rh.steps[ps];
        float vel = 0, pitch = 0;
        int weight = 0;
        switch (ch)
        {
            case 'X': vel = 1.0f;  weight = 3; break;
            case 'x': vel = 0.75f; weight = 2; break;
            case 'g': vel = 0.35f; weight = 1; break;
            case 'l': vel = 0.85f; pitch = -5.0f; weight = 2; break;
            case 'h': vel = 0.8f;  pitch = 4.0f;  weight = 2; break;
            default: break;
        }
        if (weight > 0)
        {
            // Density < 50% toglie prima i ghost, poi i colpi normali
            if (p.density < 0.5f)
            {
                const float drop = (0.5f - p.density) * 2.0f * (weight == 1 ? 1.0f : (weight == 2 ? 0.6f : 0.15f));
                if (rnd (11u) < drop) return;
            }
            if (p.euMode == 3)
            {
                const int en = std::max (1, p.euN);
                const double cycle = stepBeats * (double) std::strlen (rh.steps);
                double ph = std::fmod (ppq, cycle); if (ph < 0) ph += cycle;
                if (! euclidHit ((int) (ph / (cycle / en)), p.euK, en, p.euRot)) return;
            }
            vel = (1.0f - p.accent) * 0.8f + p.accent * vel;
            const float sw = clampf (rh.swing * p.feel + p.swing, 0.0f, 0.6f);
            scheduleHit (vel, pitch, idx, stepBeats, 0x100u, sw);
        }
        else if (p.density > 0.5f && rnd (13u) < (p.density - 0.5f) * 1.2f)
        {
            const float sw = clampf (rh.swing * p.feel + p.swing, 0.0f, 0.6f);
            scheduleHit (0.3f + 0.2f * rnd (14u), 0.0f, idx, stepBeats, 0x200u, sw); // fill
        }
        if (weight > 0) { vizHitStep.store (ps); vizHitCount.fetch_add (1); }
    }

    void scheduleHit (float vel, float pitchOff, int64_t idx, double stepBeats, uint32_t salt, float swing = 0.0f)
    {
        if (! hasSample) return;
        if (p.gate && (now - lastOnset) > (int64_t) (2.5 * beatS)) return; // segue il tuo pattern MIDI
        const double stepS = stepBeats * beatS;
        double delay = (idx & 1) ? swing * stepS : 0.0;
        delay += rnd (salt + 1u) * p.humanize * 0.02 * sr;
        vel *= 1.0f - p.humanize * 0.3f * rnd (salt + 2u);

        const int64_t grid = (int64_t) std::floor (ppq * 4.0 + 1e-9);
        Event e;
        e.pitch  = p.tune + pitchOff + (laneValue (lnPitch, grid) - 0.5f) * 2.0f * p.pitchRange;
        e.vel    = vel * laneValue (lnVel, grid);
        e.decay  = laneValue (lnDecay, grid);
        e.cutoff = laneValue (lnCutoff, grid);
        e.pan    = (laneValue (lnPan, grid) - 0.5f) * 2.0f;
        e.rev    = rnd (salt + 3u) < laneValue (lnReverse, grid);
        e.start  = laneValue (lnStart, grid) * 0.9f;
        e.glitch = rnd (salt + 4u) < clampf (p.glitch + laneValue (lnGlitch, grid), 0.0f, 1.0f);
        e.send   = laneValue (lnSpace, grid);
        const int rat = kRatchets[std::clamp ((int) std::lround (laneValue (lnRatchet, grid) * 5.0f), 0, 5)];
        for (int r = 0; r < rat && nEvents < kMaxEvents; ++r)
        {
            Event x = e;
            x.time = now + (int64_t) (delay + r * stepS / rat);
            x.vel = e.vel * (1.0f - 0.12f * (float) r);
            events[nEvents++] = x;
        }
    }

    // ------------------------------------------------------------------ sampler
    void startVoice (const Event& e)
    {
        if (! hasSample || smpLen[active] < 64) return;
        if (p.choke)
            for (auto& v : voices) if (v.on) v.kill = true;
        Voice* v = nullptr;
        for (auto& vv : voices) if (! vv.on) { v = &vv; break; }
        if (! v) { v = &voices[0]; for (auto& vv : voices) if (vv.born < v->born) v = &vv; }
        *v = Voice {};
        v->on = true;
        v->buf = active;
        v->born = now;
        const double len = smpLen[active];
        v->rate = std::exp2 (clampf (e.pitch, -36.0f, 36.0f) / 12.0f);
        v->rev = e.rev;
        v->startPos = e.rev ? len * (1.0 - e.start) - 2.0 : len * e.start;
        v->pos = v->startPos;
        v->vel = e.vel;
        v->panL = std::sqrt (clampf (1.0f - e.pan, 0.0f, 2.0f) * 0.5f) * 1.4142f;
        v->panR = std::sqrt (clampf (1.0f + e.pan, 0.0f, 2.0f) * 0.5f) * 1.4142f;
        const bool full = e.decay > 0.999f && p.decayMs >= 1999.0f;
        const float decSec = std::max (0.005f, p.decayMs * 0.001f * (0.05f + 0.95f * e.decay));
        v->envC = full ? 1.0f : std::exp (std::log (0.001f) / (decSec * (float) sr));
        v->filt = e.cutoff < 0.995f;
        if (v->filt) v->g = std::tan (kPi * clampf (200.0f * std::exp2 (e.cutoff * 6.6f), 20.0f, 0.45f * (float) sr) / (float) sr);
        v->glitch = e.glitch;
        v->gLen = std::max (24.0, kStutBeats[std::clamp (p.stutDiv, 0, 3)] * beatS);
        v->send = e.send;
    }

    void renderVoice (Voice& v, float& outL, float& outR, float& sendL, float& sendR)
    {
        const int len = smpLen[v.buf];
        double rp;
        if (v.glitch)
        {
            // stutter: micro-loop dell'attacco (rullate alla Aphex / breakcore)
            const double u = std::fmod (v.travel, v.gLen);
            rp = v.rev ? v.startPos - u : v.startPos + u;
        }
        else rp = v.pos;
        if (rp < 0 || rp >= len - 1) { v.on = false; return; }
        const int ip = (int) rp; const float f = (float) (rp - ip);
        float l = smp[v.buf][0][(size_t) ip] + (smp[v.buf][0][(size_t) ip + 1] - smp[v.buf][0][(size_t) ip]) * f;
        float r = smp[v.buf][1][(size_t) ip] + (smp[v.buf][1][(size_t) ip + 1] - smp[v.buf][1][(size_t) ip]) * f;

        if (v.glitch)
        {
            const double u = std::fmod (v.travel, v.gLen);
            const double e = std::min (32.0, v.gLen * 0.2);
            const float w = (float) std::min (1.0, std::min (u / e, (v.gLen - u) / e));
            l *= w; r *= w;
            if (++v.holdCnt >= 3) { v.holdCnt = 0; v.hold[0] = l; v.hold[1] = r; } // un po' di grana lo-fi
            l = std::round (v.hold[0] * 64.0f) / 64.0f; r = std::round (v.hold[1] * 64.0f) / 64.0f;
        }
        if (v.filt) { l = v.f[0].process (l, v.g, 1.2f, 0); r = v.f[1].process (r, v.g, 1.2f, 0); }

        // inviluppo + anti-clic
        if (v.fade < 1.0f) v.fade = std::min (1.0f, v.fade + 1.0f / 48.0f);
        v.env *= v.envC;
        if (v.kill) v.env *= 0.995f;
        const double toEnd = v.rev ? rp : (len - 1 - rp);
        const float endFade = (float) std::min (1.0, toEnd / 48.0);
        const float a = v.env * v.fade * endFade * v.vel;
        if (v.env < 1e-4f) { v.on = false; return; }
        l *= a * v.panL; r *= a * v.panR;
        outL += l; outR += r;
        sendL += l * v.send; sendR += r * v.send;

        v.travel += v.rate;
        v.pos += v.rev ? -v.rate : v.rate;
    }

    // ------------------------------------------------------------------ cut / loop
    struct CutState { bool on = false, rev = false; double src = 0, start = 0, len = 1; };

    void readHist (double pos, float& l, float& r) const
    {
        if (pos > (double) now) pos = (double) now;
        const int64_t ip = (int64_t) std::floor (pos);
        const float f = (float) (pos - (double) ip);
        const int64_t i1 = std::min (ip + 1, now);
        l = hist[0][(size_t) (ip & hmask)] + (hist[0][(size_t) (i1 & hmask)] - hist[0][(size_t) (ip & hmask)]) * f;
        r = hist[1][(size_t) (ip & hmask)] + (hist[1][(size_t) (i1 & hmask)] - hist[1][(size_t) (ip & hmask)]) * f;
    }

    void evalCut (const CutState& c, float inL, float inR, float& oL, float& oR) const
    {
        if (! c.on) { oL = inL; oR = inR; return; }
        const double u = std::fmod ((double) (now - (int64_t) c.start), c.len);
        readHist (c.rev ? c.src + c.len - 1.0 - u : c.src + u, oL, oR);
    }

    void processCut (float& l, float& r)
    {
        const double slice = kCutBeats[std::clamp (p.cutDiv, 0, 2)] * beatS;
        const int64_t ci = (int64_t) std::floor (ppq / kCutBeats[std::clamp (p.cutDiv, 0, 2)] + 1e-9);
        if (ci != lastCut)
        {
            lastCut = ci;
            prevCut = cut; cutFade = 0;
            cut = CutState {};
            if (p.cutProb > 0 && rnd (31u) < p.cutProb)
            {
                const int maxBack = std::max (1, (int) (8.0 * beatS / slice));
                const int back = 1 + (int) (rnd (32u) * (float) maxBack);
                cut.on = true;
                cut.src = (double) now - back * slice;
                cut.start = (double) now;
                cut.len = slice;
                cut.rev = rnd (33u) < p.cutRev;
            }
        }
        const int fadeN = std::max (1, (int) (0.002 * sr));
        float cl, cr;
        evalCut (cut, l, r, cl, cr);
        if (cutFade < fadeN)
        {
            float pl, pr;
            evalCut (prevCut, l, r, pl, pr);
            const float a = (float) cutFade / (float) fadeN;
            cl = pl + (cl - pl) * a; cr = pr + (cr - pr) * a;
            ++cutFade;
        }

        // Loop Hold: ripete l'ultimo pezzo finche' resta attivo
        if (p.loopHold && ! loopActive)
        {
            loopActive = true;
            loopLenS = kLoopBeats[std::clamp (p.loopLen, 0, 6)] * beatS;
            loopStartAbs = (double) now - loopLenS;
            loopT0 = now;
        }
        else if (! p.loopHold && loopActive) loopActive = false;
        const float target = loopActive ? 1.0f : 0.0f;
        loopFade += (target - loopFade) * 0.004f;
        if (loopFade > 0.0005f)
        {
            const double u = std::fmod ((double) (now - loopT0), loopLenS);
            const double X = std::min (loopLenS * 0.25, 0.005 * sr);
            float ll, lr;
            readHist (loopStartAbs + u, ll, lr);
            if (u > loopLenS - X)
            {
                const float a = (float) ((u - (loopLenS - X)) / X);
                float l2, r2;
                readHist (loopStartAbs + u - loopLenS, l2, r2);
                ll += (l2 - ll) * a; lr += (r2 - lr) * a;
            }
            cl += (ll - cl) * loopFade; cr += (lr - cr) * loopFade;
        }
        l = cl; r = cr;
    }

    Params p;
    double sr = 48000, beatS = 24000, ppq = 0, cycleStartPpq = 0;
    int64_t now = 0, lastIdx = INT64_MIN, lastEuIdx = INT64_MIN, lastGrid = INT64_MIN, lastCut = INT64_MIN;
    Rng rng;
    bool locked = false; uint32_t effSeed = 1;
    float drunk[kNumLanes] {};

    // cattura
    std::vector<float> ring[2];
    int64_t rmask = 0, capStart = 0, capTarget = 0, lastOnset = 0;
    float env = 0; bool armed = true, capturing = false; int quietCount = 0;
    std::vector<float> smp[2][2];
    int smpLen[2] {}, active = 0; bool hasSample = false;

    static constexpr int kMaxEvents = 256;
    Event events[kMaxEvents];
    int nEvents = 0;
    Voice voices[16];

    std::vector<float> hist[2];
    int64_t hmask = 0;
    CutState cut, prevCut; int cutFade = 1;
    bool loopActive = false; float loopFade = 0; double loopLenS = 1, loopStartAbs = 0; int64_t loopT0 = 0;

    float crushH[2] {}; int crushCnt = 0;
    SVF mf[2]; float fS = 0, gS = 1;
    std::vector<float> dly[2]; int dw = 0; float dlpL = 0, dlpR = 0;
    Reverb reverb;
    Limiter limiter;
};
} // namespace pw
