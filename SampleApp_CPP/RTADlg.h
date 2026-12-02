
#pragma once

#include <vector>
#include <algorithm>  
#include <string>
#include <afxcmn.h>  
#include "ScannerCommands.h"
#include <List>
#include "RtaList.h"
#include "RsmList.h"

class CRTADlg : public CDialog
{
    DECLARE_DYNAMIC(CRTADlg)

public:
    /// @brief Constructs the CRTADlg dialog.
    /// @param pParent Pointer to the parent window; NULL if there is no parent.
    CRTADlg(CWnd* pParent = NULL);
    virtual ~CRTADlg();

    //Dialog specific functions
    /// @brief Initializes dialog controls and state when the dialog is first shown.
    /// @return TRUE if focus should be set automatically; FALSE if manually set.
    virtual BOOL OnInitDialog();

    /// @brief Custom control-color handler used for themed dialog background rendering.
    /// @param pDC  Device context for the control being drawn.
    /// @param pWnd Pointer to the control window.
    /// @param nCtlColor Control type identifier.
    /// @return Handle to the brush used to paint the control background.
    afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);

    //SSDK- RTA Event Log Implementation
    /// @brief Appends an incoming RTA event entry to the event log display.
    /// @param rtaData BSTR XML payload from the RTA event notification.
    void UpdateRtaEvent(BSTR rtaData);

    enum
    {
        IDD = IDD_RTA
    };

    /// @brief Sets the ID of the currently selected scanner.
    /// @param pScannerID Pointer to a wstring containing the scanner ID.
    void SetScannerID(wstring* pScannerID);

    /// @brief Configures synchronous or asynchronous command execution mode.
    /// @param pAsync Pointer to an integer flag; non-zero enables asynchronous mode.
    void SetAsync(int* pAsync);

    /// @brief Toggles suspension of RTA event reporting for the selected scanner.
    afx_msg void OnCheckedSuspendReportingAlerts();

    /// @brief Displays the current RTA configuration settings in the grid.
    afx_msg void OnListConfigurationSettings();

    /// @brief Displays the accumulated RTA event log entries in the list.
    afx_msg void OnListEventLog();

    /// @brief Retrieves and displays the RTA events supported by the selected scanner.
    afx_msg void OnGetSupportedRTAEvents();

    /// @brief Retrieves and displays the RTA events currently registered on the scanner.
    afx_msg void OnGetRegisteredRTAEvents();

    /// @brief Registers the configured RTA event limits on the selected scanner.
    afx_msg void OnSetRTAEventStatus();

    /// @brief Retrieves and displays the current RTA event registration status.
    afx_msg void OnGetRTAEventStatus();

    /// @brief Clears all entries from the RTA configuration grid.
    afx_msg void OnClearAll();

    /// @brief Retrieves and displays the current RTA operational state of the scanner.
    afx_msg void OnGetRTAState();

    /// @brief Clears all accumulated RTA event log entries from the display.
    afx_msg void OnClearEventLog();

    /// @brief Appends a formatted error message to the event log display.
    /// @param strMessage Human-readable description of the error.
    /// @param ex         The std::exception that caused the error.
    afx_msg void LogErrorMessage(const string& strMessage, const exception& ex);

    /// @brief Returns the vector of currently supported RTA event definitions.
    /// @return 2D vector where each inner vector holds event parameters (event, stat, limits).
    vector<vector<wstring>> GetSupportedRTA();

    /// @brief Enables or disables all RTA action buttons in the dialog.
    /// @param State TRUE to enable all buttons; FALSE to disable.
    void UIButtonsState(BOOL State);

protected:
    virtual void DoDataExchange(CDataExchange* pDX);
    DECLARE_MESSAGE_MAP()
    DECLARE_TAB_WINDOW(RTA)
    BOOL RtaSuspend;
    CString RtaState;

private:
    wstring m_ScannerID;
    int m_Async;
    CScannerCommands* m_pScannerCommands;
    CBrush  m_brush;

    // Column and event-related constants
    const wstring OnLimitColumn = L"OnLimit";
    const wstring OffLimitColumn = L"OffLimit";
    const wstring EventColumn = L"Event";
    const wstring StatColumn = L"Stat";
    const wstring RegisteredColumn = L"Registered";

    // RTA-related constants
    const wstring GiftedBatteryPercentageAttribute = L"30012";
    const wstring ScannerOutOfCradleAttribute = L"38004";
    const wstring ScannerIdleAttribute = L"38001";
    const wstring RtaLimitNotSet = L"Not set";
    const wstring RtaLimitNotSupported = L"Not applicable";

    // Range limits
    const int RtaRangeMinLimit = 5;
    const int RtaRangeMaxLimitGiftedBatt = 95;
    const int RtaRangeMaxLimitScannerOutOfCradle = 600;

    // Stat validation codes
    const int RtaStatOverMax = 7;
    const int RtaStatBelowMin = 9;

    // Error messages
    const CString RegisterRtaErrorTitle = L"ERROR - Register RTA Events";
    const wstring RtaInvalidOnLimitMessage = L"Invalid values set for On-Limit";
    const wstring RtaInvalidOffLimitMessage = L"Invalid values set for Off-Limit";

    // Common strings
    const wstring forText = L" for ";
    const wstring EventPrefix = L"Event: ";
    const wstring StatPrefix = L"Stat: ";

    struct RtaEventDetails
    {
        wstring Event;
        wstring Stat;
        wstring OnLimit;
        wstring OffLimit;
    };

    // Additional controls or functions need for the RTA tab
    CRtaListCtrl RtaEventLogGridControl;
    CRtaListCtrl RtaEventsGrid;
    void InitRTAEventsLogAttribList();
    void InitRTAGetEventsAttribList();
    void InitRTAGetSupportedList();
    void SeparateSupportedandRegistered(BOOL registeredOnly);
    void UpdateRTAGrid(vector<vector<wstring>> eventDetailsList);
    vector<vector<wstring>> GetRTAEventsStatus();
    BOOL GetRTASuspendStatus();

    CButton GetSupportedRTAEvents;
    CButton GetRegisteredRTAEvents;
    CButton SetRTAEventStatus;
    CButton GetRTAEventStatus;
    CButton ClearAll;
    CButton GetRTAState;
    CButton ClearEvents;
    CButton RTASuspendCheck;
};
