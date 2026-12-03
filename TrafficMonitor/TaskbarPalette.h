#pragma once
#include <windows.h>
#include <string>

// Colour palettes for the taskbar window. Every colour the taskbar draws (text, alerts, graphs, bars, backdrop,
// network) comes from here, so a palette change is a change in one place.

enum class TaskbarPaletteId
{
    Custom,     // the user's own text/bar colours; everything else uses the Vivid colours
    Vivid,
    Dracula,
    Nord,
    Gruvbox,
    Mono,
    Count
};

// The colours of one palette in one variant (dark or light taskbar).
struct TaskbarPaletteColors
{
    COLORREF label;
    COLORREF value;
    COLORREF graph_low;     // bottom braille dot row (0-25%)
    COLORREF graph_mid;     // second row (25-50%)
    COLORREF graph_high;    // third row (50-75%); the top row uses the warning / critical colour
    COLORREF warning;       // value text and top braille row at warning level
    COLORREF critical;
    COLORREF bar;           // status bar and plot graph without an alert
    COLORREF warning_bar;
    COLORREF critical_bar;
    COLORREF backdrop;      // faint dots showing the empty part of a braille graph. GDI text has no real opacity,
                            // so this is a colour slightly off the taskbar colour instead of a transparent one
    COLORREF net_down;
    COLORREF net_up;
};

namespace TaskbarPalette
{
    // Ini value of a palette: custom, vivid, dracula, nord, gruvbox, mono.
    const wchar_t* IniName(TaskbarPaletteId id);
    // Unknown names give Custom.
    TaskbarPaletteId FromIniName(const std::wstring& name);
    // Proper name for the drop-down list. Null for Custom, whose caption is translated.
    const wchar_t* DisplayName(TaskbarPaletteId id);

    // The colours to draw with.
    // Named palette: the variant that matches the Windows taskbar theme, read from the cached
    // CWindowsSettingHelper::IsWindows10LightTheme() (no registry access here). label, value and bar are the palette's.
    // Custom: the Vivid colours, dark or light by the brightness of custom_text_color (light text means a dark taskbar).
    // Its label, value and bar are placeholders, so callers keep using the user's own colours for those.
    const TaskbarPaletteColors& Get(TaskbarPaletteId id, COLORREF custom_text_color);
}
