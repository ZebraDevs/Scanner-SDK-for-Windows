/*******************************************************************************************
*
* ©2026 Zebra Technologies Corp. and/or its affiliates.
*
********************************************************************************************/
#pragma once

#include "afxcmn.h"
#include "afxwin.h"
#include "ScannerSDKSampleApp.h"
#include "TabWindowManager.h"
#include "ScannerList.h"

enum HostMode
{
	MODE_ALL = -1,
	MODE_IBMHID = 0,
	MODE_HIDKB = 1,
	MODE_USB_OPOS = 2,
	MODE_SNAPI_IMG = 3,
	MODE_SNAPI_NO_IMG = 4,
	MODE_USB_CDC = 5,
	MODE_USB_SSI_CDC = 6,
	MODE_IBMTT = 7,
	MODE_SSI = 8,
	MODE_SSI_BT =9,
	MODE_SSI_IP = 10
};

//This structure is the basic unit of a Scanner List which contains Information for all
//discovered scanners
typedef struct _SCANNER
{
	CString Type;
	int ID{ -1 };
	CString Model;
	CString Serial;
	CString GUID;
	CString VID;
	CString PID;
	CString DoM;
	CString Firmware;
	CString ConfigName;
	int HostMode{ -2 };

} SCANNER, *PSCANNER;

//This map stores the scanner IDs and corresponding SCANNER objects.
typedef CMap<int, int, SCANNER, SCANNER>	ScannerMap;
//This map stores RSM attribute IDs and their corresponding values.
typedef CMap<int, int, std::wstring, std::wstring> RsmMap;

class CScannerSDKSampleAppDlg : public CDialog
{
public:
	
	/// @brief Constructs the main application dialog.
	/// @param pParent Pointer to the parent window; NULL if there is no parent.
	CScannerSDKSampleAppDlg(CWnd* pParent = NULL);	
	~CScannerSDKSampleAppDlg();

	/// @brief Refreshes the scanner status text displayed in the main dialog.
	void UpdateScannerStatus();

	/// @brief Creates and initialises all tab-pane dialog controllers.
	void StartupControllers();

	/// @brief Checks or unchecks all scanner-type checkboxes.
	/// @param res TRUE to check all scanner types; FALSE to uncheck.
	void CheckAllScannerTypes(bool res);

	/// @brief Clears all scanner data from the UI and internal state.
	void ClearAll();

	/// @brief Parses a discovery XML response and populates the scanner list.
	/// @param outXml BSTR XML string returned by the Discover command.
	/// @return TRUE if one or more scanners were shown; FALSE otherwise.
	bool ShowScanners(BSTR outXml);

	/// @brief Adds a newly attached scanner to the list on a PnP attach event.
	/// @param outXml BSTR XML payload from the PnP attach event.
	/// @return TRUE if the scanner was successfully added; FALSE otherwise.
	bool AddScannersOnPnP(BSTR outXml);

	/// @brief Removes a detached scanner from the list on a PnP detach event.
	/// @param outXml BSTR XML payload from the PnP detach event.
	/// @return TRUE if the scanner was found and removed; FALSE otherwise.
	bool RemoveScannerOnPnP(BSTR outXml);

	/// @brief Forces a full re-query and redisplay of connected scanners.
	void RefreshScannerList();

	/// @brief Retrieves a set of RSM attribute values for the specified scanner.
	/// @param ScannerID   Scanner ID string targeting the desired scanner.
	/// @param RsmValueMap Output: map populated with attribute ID/value pairs.
	/// @return TRUE if values were retrieved successfully; FALSE otherwise.
	bool QueryRsmValues(std::wstring ScannerID, RsmMap &RsmValueMap);

	/// @brief Routes a barcode scan data event to the Barcode tab dialog.
	/// @param reserved Reserved field; currently unused.
	/// @param scanData  BSTR XML string containing the decoded scan data.
	void OnScanData(short reserved, BSTR scanData);

	/// @brief Routes an image capture event to the Image/Video tab dialog.
	/// @param MediaBuffer Pointer to the raw image byte buffer.
	/// @param BufferSize  Size in bytes of MediaBuffer.
	void OnImageEvent(LPBYTE MediaBuffer, LONG BufferSize);

	/// @brief Routes a parameter barcode image event to the ScanToConnect tab dialog.
	/// @param MediaBuffer Pointer to the raw image byte buffer.
	/// @param BufferSize  Size in bytes of MediaBuffer.
	void ParameterBarcodeEvent(LPBYTE MediaBuffer, LONG BufferSize);

	/// @brief Routes a binary data event (e.g., document capture) to the appropriate tab.
	/// @param MediaBuffer    Pointer to the raw binary data buffer.
	/// @param BufferSize     Size in bytes of MediaBuffer.
	/// @param DataFormat     SHORT value indicating the binary data format.
	/// @param bstrScannerData Pointer to a BSTR with supplementary scanner metadata.
	void OnBinaryDataEvent(LPBYTE MediaBuffer, LONG BufferSize, SHORT DataFormat, BSTR* bstrScannerData);

	/// @brief Routes a live video frame event to the Image/Video tab dialog.
	/// @param MediaBuffer Pointer to the raw video frame byte buffer.
	/// @param BufferSize  Size in bytes of MediaBuffer.
	void OnVideoEvent(LPBYTE MediaBuffer, LONG BufferSize);	

	/// @brief Routes a scanner command response to the Logs tab and relevant dialog.
	/// @param status          Short integer status code of the completed command.
	/// @param scanCmdResponse BSTR XML string containing the command response details.
	void OnCmdResponse(short status, BSTR scanCmdResponse);

	/// @brief Handles a plug-and-play event and updates the scanner list accordingly.
	/// @param eventType Short integer; 1 = attach, 2 = detach.
	/// @param PnpXml    BSTR XML payload describing the scanner involved.
	void OnPNP(short eventType, BSTR PnpXml);

	/// @brief Routes an RMD progress event to the Configuration tab dialog.
	/// @param eventType Short integer indicating the RMD event phase.
	/// @param eventData BSTR XML payload with RMD progress details.
	void OnRMD(short eventType, BSTR eventData);

	/// @brief Handles a scanner notification event (e.g., mode or status change).
	/// @param notificationType Short integer identifying the notification type.
	/// @param pScannerData     BSTR XML payload with additional scanner details.
	void OnNotificationEvent(short notificationType,BSTR pScannerData);

	/// @brief Handles a hardware I/O notification response from the scanner.
	/// @param type Short integer identifying the I/O response type.
	/// @param data Unsigned byte carrying the I/O response payload.
	void OnIOResponse(short type, unsigned char data);

	/// @brief Iterates all known scanners and refreshes their claimed status in the UI.
    void UpdateScannerClaimedStatus();

	/// @brief Iterates all known scanners and refreshes their disabled status in the UI.
    void UpdateDisabledScannerStatus();

	/// @brief Checks whether a scanner with the given ID exists in the internal scanner map.
	/// @param scnID Integer scanner ID to look up.
	/// @return TRUE if the scanner is present in the list; FALSE otherwise.
    bool ScannerListContains(int scnID);
	enum { IDD = IDD_SCANNERSDKSAMPLEAPP_DIALOG };

protected:

	virtual void DoDataExchange(CDataExchange* pDX);
	virtual BOOL OnInitDialog();
	virtual void OnOK();
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	afx_msg void OnListItemchanged(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg void OnSelectChangeScannerCombo();

	DECLARE_MESSAGE_MAP()

public:

	/// @brief Returns a reference to the tab window manager for this dialog.
	/// @return Reference to the CTabWindowManager instance.
	CTabWindowManager& GetTabManager(){ return m_TabWndMgr;}

	/// @brief Creates and configures the scanner list control columns.
	void InitScannerListControl();

	/// @brief Synchronises the scanner combo box with the current scanner list.
	void SynchScannerCombo();

	/// @brief Sets synchronous or asynchronous command execution mode for all tab dialogs.
	/// @param Async Non-zero enables asynchronous mode; zero uses synchronous mode.
	void SetCommandMode(int Async);

	/// @brief Translates a raw protocol name string into a human-readable display name.
	/// @param Scanner        Reference to the SCANNER struct containing protocol info.
	/// @param TranslatedName Output: CString populated with the translated protocol name.
	/// @param Name           Raw protocol name wchar_t string to translate.
	/// @return TRUE if a translation was found; FALSE if the name was left unchanged.
	bool TranslateProtocolNames(SCANNER& Scanner, CString& TranslatedName, wchar_t *Name);

	/// @brief Looks up scanner information by scanner ID.
	/// @param ScannerID wstring containing the scanner ID to search for.
	/// @return Pointer to the matching SCANNER struct, or nullptr if not found.
	SCANNER* GetScannerInfo(std::wstring ScannerID);

	afx_msg void OnDiscoverScanners();
	afx_msg void OnPullTrigger();
	afx_msg void OnReleaseTrigger();

public:
	CEdit txtStatus;
	
	CList<int,int>	m_DisabledScannerList;
	CList<int,int>	m_ClaimedScannerList;


private:

	CBrush  m_brush;
	CString txtScannerSummary;
	CButton btnDiscover;
	CButton btnPullTri;
	CButton btnRelTri;
	CTabWindowManager m_TabWndMgr;
	CScannerListCtrl m_ScannerListControl;
	CComboBox cmbScanner;
	CRect m_rSettingsRect;
	bool m_OpenAndRegistered;
	class CScannerCommands *m_ScannerCommands;
	HICON m_hIcon;
	wstring SelectedScannerID;
	int Async{ 0 };

	ScannerMap		m_ScannerMap;	//Populated by During PNP Attach/Detach and a forced discovery via command interface.
public:
	afx_msg void OnTcnSelchangeTab1(NMHDR *pNMHDR, LRESULT *pResult);
};
