#include "stdafx.h"
#include "TaskbarPalette.h"
#include "WindowsSettingHelper.h"

namespace
{
    // Written as RRGGBB like in a style sheet; COLORREF stores the bytes as 0x00BBGGRR, hence RGB().
    constexpr COLORREF Hex(unsigned rgb)
    {
        return RGB((rgb >> 16) & 0xFF, (rgb >> 8) & 0xFF, rgb & 0xFF);
    }

    struct PaletteDef
    {
        const wchar_t* ini_name;
        const wchar_t* display_name;
        TaskbarPaletteColors dark;
        TaskbarPaletteColors light;
    };

    // Field order: label, value, graph_low, graph_mid, graph_high, warning, critical, bar, warning_bar, critical_bar, backdrop, net_down, net_up.
    // The Custom entry repeats Vivid so that Custom keeps the pre-palette alert, graph, backdrop and network colours.
    // Dark backdrops are kept about as dark as Vivid's (avg ~43) rather than each scheme's official background shade:
    // those are lighter than the Windows 11 taskbar and made the empty part of the graphs look busy.
    const PaletteDef PALETTES[static_cast<int>(TaskbarPaletteId::Count)]{
        { L"custom", nullptr,
            { Hex(0xFFFFFF), Hex(0xFFFFFF), Hex(0x40F06E), Hex(0xAAF03C), Hex(0xFFD700), Hex(0xFF9500), Hex(0xFF3B30), Hex(0x5A5A5A), Hex(0x784100), Hex(0x821414), Hex(0x2A333E), Hex(0x28A0FF), Hex(0xC85AFF) },
            { Hex(0x000000), Hex(0x000000), Hex(0x009628), Hex(0x6EA000), Hex(0xBE9600), Hex(0xC95C00), Hex(0xD70015), Hex(0xA0A0A0), Hex(0xFACD96), Hex(0xFAB4AF), Hex(0xCDCDCD), Hex(0x0069DC), Hex(0x8C28C8) } },
        { L"vivid", L"Vivid",
            { Hex(0xFFFFFF), Hex(0xFFFFFF), Hex(0x40F06E), Hex(0xAAF03C), Hex(0xFFD700), Hex(0xFF9500), Hex(0xFF3B30), Hex(0x5A5A5A), Hex(0x784100), Hex(0x821414), Hex(0x2A333E), Hex(0x28A0FF), Hex(0xC85AFF) },
            { Hex(0x000000), Hex(0x000000), Hex(0x009628), Hex(0x6EA000), Hex(0xBE9600), Hex(0xC95C00), Hex(0xD70015), Hex(0xA0A0A0), Hex(0xFACD96), Hex(0xFAB4AF), Hex(0xCDCDCD), Hex(0x0069DC), Hex(0x8C28C8) } },
        { L"dracula", L"Dracula",
            { Hex(0xBD93F9), Hex(0xF8F8F2), Hex(0x50FA7B), Hex(0xC3FA84), Hex(0xF1FA8C), Hex(0xFFB86C), Hex(0xFF5555), Hex(0x44475A), Hex(0x6E4F2E), Hex(0x6E2424), Hex(0x2C2D3A), Hex(0x8BE9FD), Hex(0xFF79C6) },
            { Hex(0x644AC9), Hex(0x1F1F1F), Hex(0x14710A), Hex(0x4E7010), Hex(0x846E15), Hex(0xA34D14), Hex(0xCB3A2A), Hex(0xBFBFCF), Hex(0xF0C8A8), Hex(0xF2B8B0), Hex(0xCFCFDE), Hex(0x036A96), Hex(0xA3144D) } },
        { L"nord", L"Nord",
            { Hex(0x88C0D0), Hex(0xECEFF4), Hex(0xA3BE8C), Hex(0xC7C58B), Hex(0xEBCB8B), Hex(0xD08770), Hex(0xBF616A), Hex(0x4C566A), Hex(0x6B4A3E), Hex(0x6A3A40), Hex(0x2A303B), Hex(0x81A1C1), Hex(0xB48EAD) },
            { Hex(0x5E81AC), Hex(0x2E3440), Hex(0x6A8A4F), Hex(0x8F8A3A), Hex(0xA88A2E), Hex(0xB0603E), Hex(0xA8434E), Hex(0xC3CAD6), Hex(0xEBCBB8), Hex(0xE6BFC3), Hex(0xD8DEE9), Hex(0x5E81AC), Hex(0x8C6A88) } },
        { L"gruvbox", L"Gruvbox",
            { Hex(0x8EC07C), Hex(0xEBDBB2), Hex(0xB8BB26), Hex(0xD9BC2A), Hex(0xFABD2F), Hex(0xFE8019), Hex(0xFB4934), Hex(0x504945), Hex(0x6E3A12), Hex(0x6E2218), Hex(0x302C2A), Hex(0x83A598), Hex(0xD3869B) },
            { Hex(0x427B58), Hex(0x3C3836), Hex(0x79740E), Hex(0x977514), Hex(0xB57614), Hex(0xAF3A03), Hex(0x9D0006), Hex(0xBDAE93), Hex(0xF2C9A8), Hex(0xEBB0A8), Hex(0xD5C4A1), Hex(0x076678), Hex(0x8F3F71) } },
        { L"mono", L"Mono",
            { Hex(0xA0A0A0), Hex(0xFFFFFF), Hex(0x707070), Hex(0xA0A0A0), Hex(0xD0D0D0), Hex(0xFFFFFF), Hex(0xFF453A), Hex(0x505050), Hex(0x707070), Hex(0x6E2020), Hex(0x2E2E2E), Hex(0xC0C0C0), Hex(0x909090) },
            { Hex(0x606060), Hex(0x000000), Hex(0xA0A0A0), Hex(0x707070), Hex(0x404040), Hex(0x000000), Hex(0xD70015), Hex(0xB0B0B0), Hex(0x909090), Hex(0xF2B8B0), Hex(0xD0D0D0), Hex(0x404040), Hex(0x707070) } },
    };

    int ValidIndex(TaskbarPaletteId id)
    {
        int index = static_cast<int>(id);
        return (index >= 0 && index < static_cast<int>(TaskbarPaletteId::Count)) ? index : 0;
    }
}

const wchar_t* TaskbarPalette::IniName(TaskbarPaletteId id)
{
    return PALETTES[ValidIndex(id)].ini_name;
}

TaskbarPaletteId TaskbarPalette::FromIniName(const std::wstring& name)
{
    for (int i = 0; i < static_cast<int>(TaskbarPaletteId::Count); i++)
    {
        if (name == PALETTES[i].ini_name)
            return static_cast<TaskbarPaletteId>(i);
    }
    return TaskbarPaletteId::Custom;
}

const wchar_t* TaskbarPalette::DisplayName(TaskbarPaletteId id)
{
    return PALETTES[ValidIndex(id)].display_name;
}

const TaskbarPaletteColors& TaskbarPalette::Get(TaskbarPaletteId id, COLORREF custom_text_color)
{
    bool light_taskbar;
    if (id == TaskbarPaletteId::Custom)
    {
        // The pre-palette heuristic, kept so existing setups render the same.
        int average = (GetRValue(custom_text_color) + GetGValue(custom_text_color) + GetBValue(custom_text_color)) / 3;
        light_taskbar = (average < 128);
    }
    else
    {
        light_taskbar = CWindowsSettingHelper::IsWindows10LightTheme();
    }

    const PaletteDef& def = PALETTES[ValidIndex(id)];
    return light_taskbar ? def.light : def.dark;
}
