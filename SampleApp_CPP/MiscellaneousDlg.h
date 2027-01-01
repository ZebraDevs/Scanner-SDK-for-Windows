/*******************************************************************************************
*
* ©2026 Zebra Technologies Corp. and/or its affiliates.
*
********************************************************************************************/

#pragma once
#include "ScannerCommands.h"
#include "afxwin.h"


class CMiscellaneousDlg : public CDialog
{
    DECLARE_DYNAMIC(CMiscellaneousDlg)

public:
    /// @brief Constructs the CMiscellaneousDlg dialog.
    /// @param pParent Pointer to the parent window; NULL if there is no parent.
    CMiscellaneousDlg(CWnd* pParent = NULL);   
    virtual ~CMiscellaneousDlg();

    /// @brief Sets the ID of the currently selected scanner.
    /// @param ScannerID Pointer to a wstring containing the scanner ID.
    void SetScannerID(wstring * ScannerID);

    /// @brief Configures synchronous or asynchronous command execution mode.
    /// @param ParaAsync Pointer to an integer flag; non-zero enables asynchronous mode.
    void SetAsync(int *ParaAsync);

    /// @brief Populates the SSI-CDC host mode combo box with available mode options.
    void InitSCdcSHostModeCombo();

    enum { IDD = IDD_Miscellaneous };

protected:
    virtual void DoDataExchange(CDataExchange* pDX);    

    DECLARE_MESSAGE_MAP()
    DECLARE_TAB_WINDOW(Miscellaneous)

public:

    /// @brief Retrieves and displays the CoreScanner SDK version in the UI.
    afx_msg void OnSDKVersion();

    /// @brief Retrieves and displays the connected device topology in the UI.
    afx_msg void OnGetDeviceTopology();

    /// @brief Toggles the async/sync command execution mode checkbox.
    afx_msg void OnAsyncMode();

public:
    /// @brief Initializes dialog controls and state when the dialog is first shown.
    /// @return TRUE if focus should be set automatically; FALSE if manually set.
    virtual BOOL OnInitDialog();

    /// @brief Custom control-color handler used for themed dialog background rendering.
    /// @param pDC  Device context for the control being drawn.
    /// @param pWnd Pointer to the control window.
    /// @param nCtlColor Control type identifier.
    /// @return Handle to the brush used to paint the control background.
    afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);

private:

    CBrush  m_brush;

    CButton chkAsync;

    wstring SelectedScannerID;
    int Async;
    
    CComboBox m_cmbSCdcSHostMode;

private:
    CButton m_chkSCdcSIsSilent;
    CButton m_chkSCdcSIsPermanent;
public:
    /// @brief Initiates an SSI-CDC host-mode switch for the selected scanner.
    afx_msg void OnSCdcSwitchHostMode();
};