// AppearanceSettingsDlg.cpp : implementation file
//

#include "stdafx.h"
#include "TrafficMonitor.h"
#include "AppearanceSettingsDlg.h"

// CAppearanceSettingsDlg dialog

IMPLEMENT_DYNAMIC(CAppearanceSettingsDlg, CTabDlg)

CAppearanceSettingsDlg::CAppearanceSettingsDlg(TaskBarSettingData& data, CWnd* pParent /*=NULL*/)
    : CTabDlg(IDD_APPEARANCE_SETTINGS_DIALOG, pParent), m_data(data)
{
}

CAppearanceSettingsDlg::~CAppearanceSettingsDlg()
{
}

void CAppearanceSettingsDlg::EnableControl()
{
    const bool alerts = m_data.usage_alert_colors;
    EnableDlgCtrl(IDC_USAGE_WARNING_STATIC, alerts);
    EnableDlgCtrl(IDC_USAGE_WARNING_EDIT, alerts);
    EnableDlgCtrl(IDC_USAGE_WARNING_PERCENT_STATIC, alerts);
    EnableDlgCtrl(IDC_USAGE_CRITICAL_STATIC, alerts);
    EnableDlgCtrl(IDC_USAGE_CRITICAL_EDIT, alerts);
    EnableDlgCtrl(IDC_USAGE_CRITICAL_PERCENT_STATIC, alerts);

    const bool braille = m_data.braille_graph;
    EnableDlgCtrl(IDC_BRAILLE_GRAPH_LENGTH_STATIC, braille);
    EnableDlgCtrl(IDC_BRAILLE_GRAPH_LENGTH_EDIT, braille);
    EnableDlgCtrl(IDC_BRAILLE_GRAPH_CHARS_STATIC, braille);
    EnableDlgCtrl(IDC_BRAILLE_GRAPH_NETWORK_CHECK, braille);
}

void CAppearanceSettingsDlg::CommitThresholds()
{
    // Both values are derived from the edit boxes each time and the other box is never rewritten here,
    // so typing "95" in the warning box (passing through "9") does not permanently drag the critical value along.
    int warning = max(1, min(100, m_warning_edit.GetValue()));
    int critical = max(1, min(100, m_critical_edit.GetValue()));
    if (critical < warning)
        critical = warning;
    m_data.usage_warning_threshold = warning;
    m_data.usage_critical_threshold = critical;
}

void CAppearanceSettingsDlg::CommitBrailleLength()
{
    m_data.braille_graph_length = max(2, min(20, m_braille_length_edit.GetValue()));
}

void CAppearanceSettingsDlg::ShowThresholds()
{
    m_updating_controls = true;
    m_warning_edit.SetValue(m_data.usage_warning_threshold);
    m_critical_edit.SetValue(m_data.usage_critical_threshold);
    m_updating_controls = false;
}

void CAppearanceSettingsDlg::SetControlMouseWheelEnable(bool enable)
{
    m_warning_edit.SetMouseWheelEnable(enable);
    m_critical_edit.SetMouseWheelEnable(enable);
    m_braille_length_edit.SetMouseWheelEnable(enable);
    m_palette_combo.SetMouseWheelEnable(enable);
}

bool CAppearanceSettingsDlg::InitializeControls()
{
    // One call for all three rows so the edit boxes line up across the group boxes.
    RepositionTextBasedControls({
        { CtrlTextInfo::L4, IDC_USAGE_WARNING_STATIC },
        { CtrlTextInfo::L3, IDC_USAGE_WARNING_EDIT },
        { CtrlTextInfo::L2, IDC_USAGE_WARNING_PERCENT_STATIC },
        { CtrlTextInfo::L4, IDC_USAGE_CRITICAL_STATIC },
        { CtrlTextInfo::L3, IDC_USAGE_CRITICAL_EDIT },
        { CtrlTextInfo::L2, IDC_USAGE_CRITICAL_PERCENT_STATIC },
        { CtrlTextInfo::L4, IDC_BRAILLE_GRAPH_LENGTH_STATIC },
        { CtrlTextInfo::L3, IDC_BRAILLE_GRAPH_LENGTH_EDIT },
        { CtrlTextInfo::L2, IDC_BRAILLE_GRAPH_CHARS_STATIC }
    });

    return true;
}

void CAppearanceSettingsDlg::DoDataExchange(CDataExchange* pDX)
{
    CTabDlg::DoDataExchange(pDX);
    DDX_Control(pDX, IDC_USAGE_WARNING_EDIT, m_warning_edit);
    DDX_Control(pDX, IDC_USAGE_CRITICAL_EDIT, m_critical_edit);
    DDX_Control(pDX, IDC_BRAILLE_GRAPH_LENGTH_EDIT, m_braille_length_edit);
    DDX_Control(pDX, IDC_COLOR_PALETTE_COMBO, m_palette_combo);
}


BEGIN_MESSAGE_MAP(CAppearanceSettingsDlg, CTabDlg)
    ON_BN_CLICKED(IDC_USAGE_ALERT_COLORS_CHECK, &CAppearanceSettingsDlg::OnBnClickedUsageAlertColorsCheck)
    ON_EN_CHANGE(IDC_USAGE_WARNING_EDIT, &CAppearanceSettingsDlg::OnEnChangeUsageThresholdEdit)
    ON_EN_CHANGE(IDC_USAGE_CRITICAL_EDIT, &CAppearanceSettingsDlg::OnEnChangeUsageThresholdEdit)
    ON_EN_KILLFOCUS(IDC_USAGE_WARNING_EDIT, &CAppearanceSettingsDlg::OnEnKillfocusUsageThresholdEdit)
    ON_EN_KILLFOCUS(IDC_USAGE_CRITICAL_EDIT, &CAppearanceSettingsDlg::OnEnKillfocusUsageThresholdEdit)
    ON_BN_CLICKED(IDC_BRAILLE_GRAPH_CHECK, &CAppearanceSettingsDlg::OnBnClickedBrailleGraphCheck)
    ON_EN_CHANGE(IDC_BRAILLE_GRAPH_LENGTH_EDIT, &CAppearanceSettingsDlg::OnEnChangeBrailleGraphLengthEdit)
    ON_BN_CLICKED(IDC_BRAILLE_GRAPH_NETWORK_CHECK, &CAppearanceSettingsDlg::OnBnClickedBrailleGraphNetworkCheck)
    ON_BN_CLICKED(IDC_GROUP_RELATED_ITEMS_CHECK, &CAppearanceSettingsDlg::OnBnClickedGroupRelatedItemsCheck)
    ON_CBN_SELCHANGE(IDC_COLOR_PALETTE_COMBO, &CAppearanceSettingsDlg::OnCbnSelchangeColorPaletteCombo)
END_MESSAGE_MAP()


// CAppearanceSettingsDlg message handlers

BOOL CAppearanceSettingsDlg::OnInitDialog()
{
    CTabDlg::OnInitDialog();

    m_updating_controls = true;

    // The list index equals the TaskbarPaletteId value.
    m_palette_combo.ResetContent();
    for (int i = 0; i < static_cast<int>(TaskbarPaletteId::Count); i++)
    {
        const wchar_t* name = TaskbarPalette::DisplayName(static_cast<TaskbarPaletteId>(i));
        m_palette_combo.AddString(name != nullptr ? name : theApp.m_str_table.LoadText(L"TXT_COLOR_PALETTE_CUSTOM").c_str());
    }
    m_palette_combo.SetCurSel(static_cast<int>(m_data.color_palette));

    CheckDlgButton(IDC_USAGE_ALERT_COLORS_CHECK, m_data.usage_alert_colors);
    m_warning_edit.SetRange(1, 100);
    m_critical_edit.SetRange(1, 100);
    m_warning_edit.SetValue(m_data.usage_warning_threshold);
    m_critical_edit.SetValue(m_data.usage_critical_threshold);

    CheckDlgButton(IDC_BRAILLE_GRAPH_CHECK, m_data.braille_graph);
    m_braille_length_edit.SetRange(2, 20);
    m_braille_length_edit.SetValue(m_data.braille_graph_length);
    CheckDlgButton(IDC_BRAILLE_GRAPH_NETWORK_CHECK, m_data.braille_graph_network);

    CheckDlgButton(IDC_GROUP_RELATED_ITEMS_CHECK, m_data.group_related_items);

    EnableControl();

    m_updating_controls = false;
    return TRUE;  // return TRUE unless you set the focus to a control
}


// The Apply button does not call OnOK of the tabs, so every control writes into m_data as soon as it changes.
// OnOK only repeats the edit box commits as a safety net.
void CAppearanceSettingsDlg::OnOK()
{
    CommitThresholds();
    CommitBrailleLength();

    CTabDlg::OnOK();
}


void CAppearanceSettingsDlg::OnBnClickedUsageAlertColorsCheck()
{
    m_data.usage_alert_colors = (IsDlgButtonChecked(IDC_USAGE_ALERT_COLORS_CHECK) != 0);
    EnableControl();
}


void CAppearanceSettingsDlg::OnEnChangeUsageThresholdEdit()
{
    if (m_updating_controls)
        return;
    CommitThresholds();
}


void CAppearanceSettingsDlg::OnEnKillfocusUsageThresholdEdit()
{
    // Show the value that was actually stored, e.g. a critical value raised to the warning value.
    if (m_updating_controls)
        return;
    CommitThresholds();
    ShowThresholds();
}


void CAppearanceSettingsDlg::OnBnClickedBrailleGraphCheck()
{
    m_data.braille_graph = (IsDlgButtonChecked(IDC_BRAILLE_GRAPH_CHECK) != 0);
    EnableControl();
}


void CAppearanceSettingsDlg::OnEnChangeBrailleGraphLengthEdit()
{
    if (m_updating_controls)
        return;
    CommitBrailleLength();
}


void CAppearanceSettingsDlg::OnBnClickedBrailleGraphNetworkCheck()
{
    m_data.braille_graph_network = (IsDlgButtonChecked(IDC_BRAILLE_GRAPH_NETWORK_CHECK) != 0);
}


void CAppearanceSettingsDlg::OnCbnSelchangeColorPaletteCombo()
{
    int selection = m_palette_combo.GetCurSel();
    if (selection >= 0 && selection < static_cast<int>(TaskbarPaletteId::Count))
        m_data.color_palette = static_cast<TaskbarPaletteId>(selection);
}


void CAppearanceSettingsDlg::OnBnClickedGroupRelatedItemsCheck()
{
    m_data.group_related_items = (IsDlgButtonChecked(IDC_GROUP_RELATED_ITEMS_CHECK) != 0);
}
