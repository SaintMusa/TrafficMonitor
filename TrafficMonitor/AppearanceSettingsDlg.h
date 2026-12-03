#pragma once
#include "TabDlg.h"
#include "SpinEdit.h"
#include "ComboBox2.h"

// CAppearanceSettingsDlg: the "Appearance" tab of the options dialog.
// Home for look-and-feel settings of the taskbar window that are not part of the Taskbar tab.

class CAppearanceSettingsDlg : public CTabDlg
{
    DECLARE_DYNAMIC(CAppearanceSettingsDlg)

public:
    // data is the TaskBarSettingData owned by CTaskBarSettingsDlg (m_tab2_dlg.m_data). The tab edits it in place
    // instead of keeping a copy, because CTrafficMonitorDlg::ApplySettings copies that one struct wholesale.
    CAppearanceSettingsDlg(TaskBarSettingData& data, CWnd* pParent = NULL);
    virtual ~CAppearanceSettingsDlg();

    virtual void OnOK() override;

    // Dialog data
#ifdef AFX_DESIGN_TIME
    enum { IDD = IDD_APPEARANCE_SETTINGS_DIALOG };
#endif

protected:
    TaskBarSettingData& m_data;

    CSpinEdit m_warning_edit;
    CSpinEdit m_critical_edit;
    CSpinEdit m_braille_length_edit;
    CComboBox2 m_palette_combo;

    // True while the controls are filled from m_data, so the EN_CHANGE notifications this causes are ignored.
    bool m_updating_controls{ true };

protected:
    void EnableControl();
    // Reads the edit boxes, clamps the values like the ini loader does and stores them in m_data.
    void CommitThresholds();
    void CommitBrailleLength();
    // Shows the stored (clamped) threshold values in the edit boxes.
    void ShowThresholds();

    virtual void SetControlMouseWheelEnable(bool enable) override;
    virtual bool InitializeControls() override;
    virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

    DECLARE_MESSAGE_MAP()
public:
    virtual BOOL OnInitDialog();
    afx_msg void OnBnClickedUsageAlertColorsCheck();
    afx_msg void OnEnChangeUsageThresholdEdit();
    afx_msg void OnEnKillfocusUsageThresholdEdit();
    afx_msg void OnBnClickedBrailleGraphCheck();
    afx_msg void OnEnChangeBrailleGraphLengthEdit();
    afx_msg void OnBnClickedBrailleGraphNetworkCheck();
    afx_msg void OnBnClickedGroupRelatedItemsCheck();
    afx_msg void OnCbnSelchangeColorPaletteCombo();
};
