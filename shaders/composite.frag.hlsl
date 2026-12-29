// NES composite video, written for this port from the published signal maths (nesdev wiki "NTSC video"):
// the PPU does not output RGB. Each pixel is 8 samples of a square wave between two voltage levels, 12 samples per
// colour-burst cycle; the hue picks the phase, the brightness level the voltages, and the emphasis bits attenuate
// the phases of their colours. A TV separates brightness (Y) and colour (I, Q) again, which softens edges and lets
// colours bleed and fringe: the composite look. This pass does that decode per output texel.
//
// Input: the index texture (blue = palette index 0-63, green = PPUMASK emphasis bits 0-7 of the line), read with
// Load (no filtering). Output: RGB at 4 texels per NES pixel (2 signal samples per texel).
// params.x = chroma window in samples (24 = default colour bleed), params.y = saturation, params.z = sharpness
// (0 = 12-sample luma box, 1 = 8-sample luma box).
// Both NTSC field phases are decoded and averaged (the picture does not crawl; like a "merged fields" option).
#include "common.hlsli"

static const float LO[4] = {0.350, 0.518, 0.962, 1.550};
static const float HI[4] = {1.094, 1.506, 1.962, 1.962};
static const float BLACK = 0.518;
static const float WHITE = 1.962;
static const float ATTEN = 0.746;
static const float PI = 3.14159265;
// Precomputed cos/sin for PI * (phase + 4) / 6.0 (phase 0..11)
static const float COS_PH[12] = {
    -0.50000000, -0.86602540, -1.00000000, -0.86602540, -0.50000000,  0.00000000,
     0.50000000,  0.86602540,  1.00000000,  0.86602540,  0.50000000,  0.00000000
};
static const float SIN_PH[12] = {
     0.86602540,  0.50000000,  0.00000000, -0.50000000, -0.86602540, -1.00000000,
    -0.86602540, -0.50000000,  0.00000000,  0.50000000,  0.86602540,  1.00000000
};

int2 pixel_at(int sample, int y, int width)
{
    int x = sample >> 3; // 8 samples per pixel
    if (sample < 0 || x >= width)
        return int2(0x0F, 0); // outside the picture: black
    float4 t = src_tex.Load(int3(x, y, 0));
    return int2((int)(t.b * 255.0 + 0.5), (int)(t.g * 255.0 + 0.5));
}

float level(int2 px, int phase)
{
    int hue = px.x & 15, lv = (px.x >> 4) & 3, e = px.y;
    float low = LO[lv], high = HI[lv];
    if (hue == 0)
        low = high;
    else if (hue == 13)
        high = low;
    else if (hue > 13)
        low = high = BLACK;
    float v = ((hue + phase) % 12) < 6 ? high : low;
    if (hue < 14 && (((e & 1) && ((12 + phase) % 12) < 6) || ((e & 2) && ((4 + phase) % 12) < 6) ||
                     ((e & 4) && ((8 + phase) % 12) < 6)))
        v *= ATTEN;
    return (v - BLACK) / (WHITE - BLACK);
}

float3 decode(int center, int y, int width, int line_phase)
{
    int half_c = (int)params.x / 2;
    int luma_half = params.z > 0.5 ? 4 : 6;
    float yy = 0, ii = 0, qq = 0, wsum = 0;
    for (int s = -half_c; s < half_c; s++) {
        int smp = center + s;
        int phase = (line_phase + smp) % 12;
        if (phase < 0)
            phase += 12;
        float v = level(pixel_at(smp, y, width), phase);
        if (s >= -luma_half && s < luma_half)
            yy += v;
        float w = 0.5 + 0.5 * cos(PI * (s + 0.5) / half_c); // Hann window: colour softer than brightness
        ii += v * COS_PH[phase] * w;
        qq += v * SIN_PH[phase] * w;
        wsum += w;
    }
    yy /= 2.0 * luma_half;
    ii = ii / wsum * 2.0 * 0.5 * params.y; // *2 / 2: window mean of cos^2 is 1/2, as in the 12-sample palette decode
    qq = qq / wsum * 2.0 * 0.5 * params.y;
    float3 rgb = float3(yy + 0.946882 * ii + 0.623557 * qq, yy - 0.274788 * ii - 0.635691 * qq,
                        yy - 1.108545 * ii + 1.709007 * qq);
    return pow(saturate(rgb), 1.0 / 1.15);
}

float4 main(PSIn i) : SV_Target0
{
    int width = max(1, (int)(src_size.x + 0.5));
    int height = max(1, (int)(src_size.y + 0.5));
    int x = clamp((int)(i.uv.x * src_size.x * 4.0), 0, width * 4 - 1); // output texel (4 per pixel)
    int y = clamp((int)(i.uv.y * src_size.y), 0, height - 1);
    int center = x * 2 + 1;
    int line_phase = (y * 4) % 12; // each line starts 341 * 8 samples later: +4 phases
    // Average all 3 PPU NTSC field phases (0, +4, +8) for symmetric, crawl-free chroma
    float3 c = (decode(center, y, width, line_phase) +
                decode(center, y, width, (line_phase + 4) % 12) +
                decode(center, y, width, (line_phase + 8) % 12)) * (1.0 / 3.0);
    return float4(c, 1.0);
}
