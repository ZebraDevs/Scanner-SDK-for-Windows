/*******************************************************************************************
*
* ©2026 Zebra Technologies Corp. and/or its affiliates.
*
********************************************************************************************/

#pragma once
#include "ScannerCommands.h"

#include "afxwin.h"
#include "afxcmn.h"

const int PARAM_PERSISTANCE_ON = 0x0001;   //Parameters persistance on 
const int PARAM_PERSISTANCE_OFF = 0x0000;  //Parameters persistance off  

class CConfigurationDlg : public CDialog
{
	DECLARE_DYNAMIC(CConfigurationDlg)

public:

	/// @brief Constructs the CConfigurationDlg dialog.
	/// @param pParent Pointer to the parent window; NULL if there is no parent.
	CConfigurationDlg(CWnd* pParent = NULL);   
	virtual ~CConfigurationDlg();

	/// @brief Sets the ID of the currently selected scanner.
	/// @param ScannerID Pointer to a wstring containing the scanner ID.
	void SetScannerID(wstring * ScannerID);

	/// @brief Configures synchronous or asynchronous command execution mode.
	/// @param ParaAsync Pointer to an integer flag; non-zero enables asynchronous mode.
	void SetAsync(int *ParaAsync);

	/// @brief Enables or disables the Abort Firmware Update button.
	/// @param bState TRUE to enable the button; FALSE to disable it.
	void SetAbortFirmwareState(BOOL bState);

	/// @brief Handles an RMD (Remote Management Download) progress event.
	/// @param eventType Short integer indicating the RMD event type.
	/// @param eventData BSTR XML payload containing RMD progress details.
	void OnRMDEvent(short eventType, BSTR eventData);

	/// @brief Handles a configuration-related event from the scanner.
	/// @param eventType Short integer indicating the configuration event type.
	/// @param eventData BSTR XML payload containing configuration event details.
	void OnConfigEvent(short eventType, BSTR eventData);

	/// @brief Parses a firmware/config response event XML for progress details.
	/// @param RespXml     XML string from the firmware or configuration event.
	/// @param nMax        Output: maximum progress value.
	/// @param nProgress   Output: current progress value.
	/// @param sStatus     Output: human-readable status description.
	/// @param csScannerID Output: ID of the scanner being updated.
	/// @return TRUE if parsing succeeded; FALSE otherwise.
	bool ReadFirmwareConfigResponseEventXML(BSTR RespXml, int* nMax, int* nProgress, wstring* sStatus, wstring* csScannerID);

	/// @brief Updates the claimed status indicator in the UI for a specific scanner.
	/// @param scnID Integer scanner ID whose claimed status should be refreshed.
    void UpdateClaimedStatus(int scnID);

	/// @brief Populates the protocol combo box with available host protocol options.
 	void InitProtocolCombo();

	enum { IDD = IDD_Configuration };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    

	DECLARE_MESSAGE_MAP()
	DECLARE_TAB_WINDOW(Advanced)

public:
	/// @brief Opens a file browser dialog to select a firmware file path.
	afx_msg void OnBrowse();

	/// @brief Initiates a firmware update for the selected scanner using the specified file.
	afx_msg void OnUpdateFirmware();

	/// @brief Sends a command to abort an in-progress firmware update.
	afx_msg void OnAbortFirmwareUpdate();

	/// @brief Launches the newly installed firmware on the selected scanner.
	afx_msg void OnLaunchFirmware();

	/// @brief Toggles the claimed state of the selected scanner (claim or release).
	afx_msg void OnClaimScanner();

	/// @brief Handles a change in the protocol combo box selection.
	afx_msg void OnChangeProtocol();

	/// @brief Opens a file browser dialog to select a configuration file to upload.
	afx_msg void OnLoadConfigBrowse();

	/// @brief Uploads the selected configuration file to the scanner.
	afx_msg void OnUploadConfig();

	/// @brief Returns a reference to the currently selected scanner protocol type.
	/// @return Reference to the static integer holding the protocol value.
	int& QueryScannerProtocol()
	{
		static int proto = SCANNER_TYPES_ALL; //default;
		return proto;
	}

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
	CButton ChkClaim;
	CEdit txtFWPath;
	CEdit txtLCPath;
	CBrush  m_brush;
	CProgressCtrl FWprogress;
	CProgressCtrl LCprogress;
	CButton m_chkBulk;
	CComboBox m_cmbProtocol;

	wstring SelectedScannerID;
	int Async;
public:
	afx_msg void OnBnClickedButtonDecodetonebrrowse();
	afx_msg void OnBnClickedButtonDecodetoneerase();
	afx_msg void OnBnClickedButtonDecodetoneupload();
	// Decode Tone File Path Text Box
	CEdit txtDecodeToneFilePath;
	afx_msg void OnBnClickedButtonElectricFenceCustomToneBrowse();
	// Electric fence custom tone wave file name
	CEdit txtElectricFenceCustomToneWaveFileName;
	afx_msg void OnBnClickedButtonElectricFenceCustomToneUpload();
	afx_msg void OnBnClickedButtonElectricFenceCustomToneErase();
};
