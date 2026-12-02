/*******************************************************************************************
*
* ©2026 Zebra Technologies Corp. and/or its affiliates.
*
********************************************************************************************/
#pragma once
#include "ScannerCommands.h"
#include "afxwin.h"

static std::wstring ScannerLEDTypes[] = { L"43", L"42", L"45", L"46", L"47", L"48"};


class CScannerActionDlg : public CDialog
{
    DECLARE_DYNAMIC(CScannerActionDlg)
    const std::wstring defaultVibrationDuration = L"10";

public:
    /// @brief Constructs the CScannerActionDlg dialog.
    /// @param pParent Pointer to the parent window; NULL if there is no parent.
    CScannerActionDlg(CWnd* pParent = NULL);   
    virtual ~CScannerActionDlg();

    /// @brief Populates the beep type combo box with available beep pattern options.
    void InitBeepList();

    /// @brief Populates the LED combo box with available LED indicator options.
    void InitLEDCombo();

    /// @brief Populates the host-mode combo box filtered to the scanner's current protocol.
    /// @param CurrentHostProtocol Integer identifying the scanner's current host protocol.
    void InitHostCombo(int CurrentHostProtocol);

    /// @brief Populates the pager-motor duration control with default values.
    void InitPagerMotor();

    /// @brief Sets the ID of the currently selected scanner.
    /// @param ScannerID Pointer to a wstring containing the scanner ID.
    void SetScannerID(wstring * ScannerID);

    /// @brief Configures synchronous or asynchronous command execution mode.
    /// @param ParaAsync Pointer to an integer flag; non-zero enables asynchronous mode.
    void SetAsync(int *ParaAsync);

    /// @brief Checks whether every character in the string is a decimal digit.
    /// @param str The string to validate.
    /// @return TRUE if all characters are digits; FALSE otherwise.
    bool IsDigit(const std::string str);

    enum { IDD = IDD_ScannerActions };

    /// @brief Sends a reboot command to the selected scanner.
    afx_msg void OnReboot();

    /// @brief Sends a disable-scanner command to the selected scanner.
    afx_msg void OnDisableScanner();

    /// @brief Sends an enable-scanner command to the selected scanner.
    afx_msg void OnEnableScanner();

    /// @brief Turns on the aiming beam of the selected scanner.
    afx_msg void OnAimOn();

    /// @brief Turns off the aiming beam of the selected scanner.
    afx_msg void OnAimOff();

    /// @brief Turns on the selected LED indicator on the scanner.
    afx_msg void OnLEDOn();

    /// @brief Turns off the selected LED indicator on the scanner.
    afx_msg void OnLEDOff();

    /// @brief Commands the scanner to emit the selected beep pattern.
    afx_msg void OnBeep();

    /// @brief Switches the selected scanner to the chosen host communication mode.
    afx_msg void OnSwitchHostMode();

    /// @brief Disconnects the selected Bluetooth scanner from the host.
    afx_msg void OnDisconnect();

    /// @brief Initializes dialog controls and state when the dialog is first shown.
    /// @return TRUE if focus should be set automatically; FALSE if manually set.
    virtual BOOL OnInitDialog();

    /// @brief Custom control-color handler used for themed dialog background rendering.
    /// @param pDC  Device context for the control being drawn.
    /// @param pWnd Pointer to the control window.
    /// @param nCtlColor Control type identifier.
    /// @return Handle to the brush used to paint the control background.
    afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);

    /// @brief Commands the scanner pager motor to vibrate for the specified duration.
    afx_msg void OnPagerMotor();

protected:
    virtual void DoDataExchange(CDataExchange* pDX);    

    DECLARE_MESSAGE_MAP()
    DECLARE_TAB_WINDOW(ScannerActions)

 
private:

    CBrush  m_brush;
    CComboBox CmbLED;
    CButton ChkEnableScanner;
    CButton ChkSilence;
    wstring SelectedScannerID;
    int Async;

    CComboBox m_cmbBeeps;
    CComboBox m_cmbHostVariants;
    CButton chkSilentSwitch;
    CButton chkPermanentChange;

    CButton m_btnScannerEnable;
    CButton m_btnScannerDisable;
    CEdit m_editPMDuration;
};
