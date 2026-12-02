#pragma once
#include "ScannerCommands.h"
#include "afxwin.h"
#include "EmbeddedBrowser.h"
#include "ImageVideoDlg.h"




// CScanToConnectDlg dialog

class CScanToConnectDlg : public CDialog
{
	DECLARE_DYNAMIC(CScanToConnectDlg)

public:
	/// @brief Constructs the CScanToConnectDlg dialog.
	/// @param pParent Pointer to the parent window; NULL if there is no parent.
	CScanToConnectDlg(CWnd* pParent = NULL);   // standard constructor
	virtual ~CScanToConnectDlg();

	/// @brief Sets the ID of the currently selected scanner.
	/// @param ScannerID Pointer to a wstring containing the scanner ID.
	void SetScannerID(wstring * ScannerID);
	wstring SelectedScannerID;

	/// @brief Custom control-color handler used for themed dialog background rendering.
	/// @param pDC  Device context for the control being drawn.
	/// @param pWnd Pointer to the control window.
	/// @param nCtlColor Control type identifier.
	/// @return Handle to the brush used to paint the control background.
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);

	/// @brief Initializes dialog controls and state when the dialog is first shown.
	/// @return TRUE if focus should be set automatically; FALSE if manually set.
	virtual BOOL OnInitDialog();

	/// @brief Configures synchronous or asynchronous command execution mode.
	/// @param ParaAsync Pointer to an integer flag; non-zero enables asynchronous mode.
	void SetAsync(int *ParaAsync);

	/// @brief Processes a parameter barcode image received from the scanner.
	/// @param MediaBuffer Pointer to the raw image byte buffer.
	/// @param BufferSize  Size in bytes of MediaBuffer.
	void OnParameterBarcode(LPBYTE MediaBuffer, LONG BufferSize);

	/// @brief Sends a command to retrieve a Bluetooth pairing barcode from the scanner.
	void RequestPairingBarcode();

	/// @brief Enables or disables all user-interactive UI controls in the dialog.
	/// @param state TRUE to enable controls; FALSE to disable.
	void EnableUIControllers(BOOL state);

// Dialog Data
	enum { IDD = IDD_ScanToConnect };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
	DECLARE_TAB_WINDOW(ScanToConnect)
		void ClearImageCache()
	{
		if(m_ImageData.ImageData)
		{
			delete[] m_ImageData.ImageData;
			m_ImageData.ImageData = 0;
		}
		m_ImageData.ImageSize = 0;
	}
private:
	int Async;
	CBrush  m_brush;
	CRender m_RenderEngine;
	IMAGE_DATA m_ImageData;

public:
	afx_msg void OnCbnSelchangeComboScannertype();
	CComboBox m_cmbScannerType;
	CComboBox m_cmbProtocolName;
	CComboBox m_cmbHostName;
	CComboBox m_cmbDefaultOption;
	CComboBox m_cmbImageSize;
	CStatic m_picPairingBarcode;
	afx_msg void OnBnClickedButtonSavebarcode();
	CButton m_btnSaveBarcode;
};
