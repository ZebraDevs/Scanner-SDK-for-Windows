/*******************************************************************************************
*
* ©2026 Zebra Technologies Corp. and/or its affiliates.
*
********************************************************************************************/

#pragma once
#include "ScannerCommands.h"
#include "afxwin.h"
#include "EmbeddedBrowser.h"


class CBarcodeDlg : public CDialog
{
	DECLARE_DYNAMIC(CBarcodeDlg)

public:
	/// @brief Constructs the CBarcodeDlg dialog.
	/// @param pParent Pointer to the parent window; NULL if there is no parent.
	CBarcodeDlg(CWnd* pParent = NULL);   
	virtual ~CBarcodeDlg();

	/// @brief Displays decoded barcode scan data in the dialog text fields.
	/// @param scanData Decoded scan data string received from the scanner event.
	void SetBarcode(BSTR scanData);

	/// @brief Sets the ID of the currently selected scanner.
	/// @param ScannerID Pointer to a wstring containing the scanner ID.
	void SetScannerID(wstring * ScannerID);
	wstring SelectedScannerID;
	int Async;

	/// @brief Configures synchronous or asynchronous command execution mode.
	/// @param ParaAsync Pointer to an integer flag; non-zero enables asynchronous mode.
	void SetAsync(int *ParaAsync);

	enum
	{
		IDD = IDD_Barcode
	};

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    

	DECLARE_MESSAGE_MAP()
	DECLARE_TAB_WINDOW(Barcode)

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

	/// @brief Flushes a pending Macro PDF barcode sequence for the selected scanner.
	afx_msg void OnFlushMacroPDF();

	/// @brief Aborts an active Macro PDF barcode sequence for the selected scanner.
	afx_msg void OnAbortMacroPDF();

	/// @brief Clears all displayed barcode data from the dialog text fields.
	afx_msg void OnClear();

	/// @brief Loads locale-specific configuration and updates language-selection controls.
	void SetLocaleConfigInfo();

private:
	/// @brief Returns the human-readable symbology name for a given barcode type code.
	/// @param Code Integer barcode type identifier.
	/// @return LPCTSTR string containing the symbology name, or an empty string if unknown.
	LPCTSTR GetSymbology(int Code);

private:
	CEdit txtDecodedData;
	CEdit txtSymbology;
	//CEdit txtRawData;
	//CEmbeddedBrowser m_EmbeddedBrowser;
	CBrush  m_brush;
	bool m_bDisableEvents;
	

	CButton m_chkEnableLocaleSelection;
	CButton m_chkDriverADF;
	CComboBox m_cmbSelectLocale;

	afx_msg void OnBnClickedEnablelang();
	afx_msg void OnCbnSelchangeCmblang();

	afx_msg void SetDriverADFbyPath();
	afx_msg void SetDriverADFbySource();
	afx_msg void OnEditScript();
	afx_msg void OnBrowseScript();
	afx_msg void OnSelectDriverADF();
	afx_msg void ResetDriverADF();

	CStringW	m_DADFSource;
	CStringW	m_DADFPath;

public:
	CEdit m_editBarcode;
};
