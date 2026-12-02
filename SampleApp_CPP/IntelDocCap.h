/*******************************************************************************************
*
* ©2026 Zebra Technologies Corp. and/or its affiliates.
*
********************************************************************************************/
#pragma once
#include "ScannerCommands.h"
#include "afxwin.h"
#include "ImageVideoDlg.h"


//Simple struct to store image data for saving cached images.
typedef struct _DOCCAP_IMAGE
{
	LPBYTE ImageData;
	DWORD  ImageSize;

} DOCCAP_IMAGE_DATA;

// CIntelDocCap dialog

class CIntelDocCap : public CDialog
{
	DECLARE_DYNAMIC(CIntelDocCap)

public:
	/// @brief Constructs the CIntelDocCap dialog.
	/// @param pParent Pointer to the parent window; NULL if there is no parent.
	CIntelDocCap(CWnd* pParent = NULL);   // standard constructor
	virtual ~CIntelDocCap();

	/// @brief Processes a binary data event carrying a document-capture image.
	/// @param MediaBuffer     Pointer to the raw binary data buffer.
	/// @param BufferSize      Size in bytes of MediaBuffer.
	/// @param DataFormat      SHORT value identifying the binary data format.
	/// @param bstrScannerData Pointer to a BSTR with supplementary scanner metadata.
	void OnBinaryDataEventCapture(LPBYTE MediaBuffer, LONG BufferSize, SHORT DataFormat, BSTR* bstrScannerData);

// Dialog Data
	enum { IDD = IDD_IntelDocCap };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
	DECLARE_TAB_WINDOW(IDC)
	
	
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);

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
	CBrush  m_brush;
	DOCCAP_IMAGE_DATA m_ImageData;
	CRender m_RenderEngine;

	/// @brief Populates the document-capture configuration combo box with available options.
	void InitDocCapConfCombo();
	int Async;

	/// @brief Retrieves the value of a single RSM attribute from the selected scanner.
	/// @param opcode Integer RSM attribute ID to retrieve.
	/// @return wstring containing the attribute value, or an empty string on failure.
	std::wstring RSMGet(int opcode);

	/// @brief Sets or stores a single RSM attribute on the selected scanner.
	/// @param opcode   Integer RSM attribute ID to write.
	/// @param value    New attribute value as a wstring.
	/// @param dataType RSM data type string for the attribute (e.g., "B", "W", "D", "S").
	/// @param isStore  TRUE to persistently store the value; FALSE for a temporary set.
	/// @return Zero on success, or a non-zero error code on failure.
	int RSMSet(int opcode, wstring value, wstring dataType, bool isStore = false);
	::wstring wsSelectedDataType;

	/// @brief Returns the human-readable symbology name for a given barcode type code.
	/// @param Code Integer barcode type identifier.
	/// @return LPCTSTR string name of the barcode symbology.
	LPCTSTR GetSymbology(int Code);

	/// @brief Returns the file extension and filter string for the current capture image type.
	/// @param Ext    Output: CString populated with the file extension (e.g., ".jpg").
	/// @param Filter Output: CString populated with the file dialog filter string.
	VOID GetImageType(CString &Ext, CString &Filter);

public:
	CEdit m_edit_DecodData;

	/// @brief Initializes dialog controls and state when the dialog is first shown.
	/// @return TRUE if focus should be set automatically; FALSE if manually set.
	virtual BOOL OnInitDialog();
	wstring SelectedScannerID;

	CStatic m_PicControl;
	// DocCap Configurations
	CComboBox m_cmbDocCapConf;

	/// @brief Updates the displayed configuration value when the user changes the combo selection.
	afx_msg void OnCbnSelchangeComboIdcParam();
	// DOcCap configuration values
	CEdit m_edit_DocCapConfValue;

	/// @brief Sets the ID of the currently selected scanner.
	/// @param ScannerID Pointer to a wstring containing the scanner ID.
	void SetScannerID(std::wstring *ScannerID);

	/// @brief Configures synchronous or asynchronous command execution mode.
	/// @param ParaA Pointer to an integer flag; non-zero enables asynchronous mode.
	void SetAsync(int *ParaA);

	/// @brief Sends a set-parameter command for the selected DocCap configuration attribute.
	afx_msg void OnBnClickedButtonIdcParamSet();

	/// @brief Retrieves and displays the value of the selected DocCap configuration attribute.
	afx_msg void OnBnClickedButtonIdcParamGet();

	/// @brief Persistently stores the selected DocCap configuration attribute on the scanner.
	afx_msg void OnBnClickedButtonIdcParamStore();
	// Doc Cap Barode Symbology Text Box
	CEdit m_edit_DocCapBarcodeSymbology;

	/// @brief Clears the decoded data, image, and symbology fields in the dialog.
	afx_msg void OnBnClickedButtonIdcClear();

	/// @brief Toggles HID keyboard-emulator input mode for document capture decode data.
	afx_msg void OnBnClickedCheckUseHid();
	// USE HID Check box
	CButton m_chkUseHID;

	/// @brief Opens a save-file dialog and writes the cached capture image to disk.
	afx_msg void OnBnClickedButtonIdcSaveImage();
};
