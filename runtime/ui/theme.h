// Super Odyssey PC Recomp's look (runtime/ui): unified obsidian + Mario Red + Coin Gold palette
// across the start page, in-game settings menu, option rows, controls page, and on-screen keyboard.
// (The icon keeps its pipe green: tools/make_icon.py.)
#pragma once
#include "imgui.h"

#define THEME_RGB(r, g, b, a) ImVec4((r) / 255.0f, (g) / 255.0f, (b) / 255.0f, (a))

// Obsidian charcoal surfaces with subtle elevation hierarchy
static const ImVec4 kPanelV        = THEME_RGB(11, 12, 16, 1.0f);     // main menu canvas & start card
static const ImVec4 kSidebarV      = THEME_RGB(20, 22, 29, 1.0f);     // tab bar, description card, info boxes
static const ImVec4 kSurfaceV      = THEME_RGB(28, 30, 39, 1.0f);     // option rows, secondary buttons
static const ImVec4 kSurfaceHoverV = THEME_RGB(40, 44, 56, 1.0f);     // hovered / focused row band
static const ImVec4 kBoxV          = THEME_RGB(37, 40, 52, 1.0f);     // value control pill
static const ImVec4 kBoxHotV       = THEME_RGB(52, 56, 72, 1.0f);     // hovered / focused value pill

// Authentic Mario Red primary accent (CTAs, active highlights, sliders, progress)
static const ImVec4 kAccentV       = THEME_RGB(228, 0, 25, 1.0f);     // Mario Red primary CTA
static const ImVec4 kAccentHotV    = THEME_RGB(255, 31, 56, 1.0f);    // Mario Red hover
static const ImVec4 kAccentDeepV   = THEME_RGB(168, 0, 18, 1.0f);     // Mario Red pressed
static const ImVec4 kAccentRestV   = THEME_RGB(185, 24, 42, 0.85f);   // muted crimson
static const ImVec4 kAccentTintV   = THEME_RGB(228, 0, 25, 0.16f);    // subtle crimson tint
static const ImVec4 kAccentSoftV   = THEME_RGB(255, 226, 138, 1.0f);  // soft gold text for non-default bindings

// Focus outline (Mario Red) & Coin Gold (badges, non-default markers, accents)
static const ImVec4 kGoldV         = THEME_RGB(228, 0, 25, 1.0f);     // focus ring, active underline, slider fill
static const ImVec4 kCoinV         = THEME_RGB(245, 197, 66, 1.0f);   // Odyssey Coin Gold: badges & modified marks
static const ImVec4 kRestartBgV    = THEME_RGB(224, 154, 43, 0.16f);  // amber restart banner fill

// Typography & hairlines
static const ImVec4 kTextV         = THEME_RGB(246, 247, 250, 1.0f);
static const ImVec4 kTextDimV      = THEME_RGB(168, 173, 186, 1.0f);  // secondary text, inactive tabs
static const ImVec4 kTextOffV      = THEME_RGB(98, 102, 114, 1.0f);   // greyed-out controls
static const ImVec4 kLineV         = THEME_RGB(255, 255, 255, 0.10f); // separators
static const ImVec4 kRimV          = THEME_RGB(255, 255, 255, 0.09f); // 1px elevated card rim highlight
static const ImVec4 kWarnV         = THEME_RGB(235, 168, 52, 1.0f);   // warnings, conflicts, restart notice

static inline ImU32 theme_u32(ImVec4 c, float alpha = -1) {
    if (alpha >= 0) c.w = alpha;
    return ImGui::ColorConvertFloat4ToU32(c);
}
#define kAccent theme_u32(kAccentV)
#define kAccentDim theme_u32(kAccentV, 0.43f)
#define kText theme_u32(kTextV)
#define kTextDim theme_u32(kTextDimV)
#define kTextOff theme_u32(kTextOffV)
#define kGold theme_u32(kGoldV)
#define kCoin theme_u32(kCoinV)
#define kRim theme_u32(kRimV)

// The icon's pipe (tools/make_icon.py) in a square of `size` at p: a green pipe with its wider lip, a light stripe and
// a dark shade, and a small gold star above it. bg: the colour behind it (unused, kept for the callers).
static inline void theme_logo(ImDrawList *dl, ImVec2 p, float size, ImU32 col, ImU32 bg) {
    (void)bg;
    float u = size / 16;  // the icon's 16-pixel grid
    auto r = [&](float x, float y, float w, float h, ImU32 c) {
        dl->AddRectFilled(ImVec2(p.x + x * u, p.y + y * u), ImVec2(p.x + (x + w) * u, p.y + (y + h) * u), c);
    };
    ImU32 dark = IM_COL32(16, 80, 36, 255), light = IM_COL32(150, 236, 130, 255), edge = IM_COL32(8, 40, 18, 255);
    ImU32 gold = IM_COL32(245, 197, 66, 255);
    r(4, 9, 8, 7, edge), r(5, 9, 6, 7, col), r(6, 9, 1, 7, light), r(9, 9, 2, 7, dark);  // the body
    r(3, 6, 10, 4, edge), r(3.5f, 6.5f, 9, 3, col), r(4.5f, 6.5f, 1, 3, light), r(10, 6.5f, 2.5f, 3, dark);  // the lip
    r(7, 1, 2, 4, gold), r(6, 2, 4, 2, gold), r(5, 2.5f, 6, 1, gold);  // the star
}
