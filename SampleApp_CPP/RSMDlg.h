/*******************************************************************************************
*
* ©2026 Zebra Technologies Corp. and/or its affiliates.
*
********************************************************************************************/
#pragma once
#include "ScannerCommands.h"
#include "afxcmn.h"
#include "RsmList.h"

class CRSMDlg : public CDialog
{
	DECLARE_DYNAMIC(CRSMDlg)

public:

	//Constructor/Destructor
	/// @brief Constructs the CRSMDlg dialog.
	/// @param pParent Pointer to the parent window; NULL if there is no parent.
	CRSMDlg(CWnd* pParent = NULL);   
	virtual ~CRSMDlg();

	/// @brief Sets the ID of the currently selected scanner.
	/// @param ScannerID Pointer to a wstring containing the scanner ID.
	void SetScannerID(wstring * ScannerID);

	/// @brief Configures synchronous or asynchronous command execution mode.
	/// @param ParaAsync Pointer to an integer flag; non-zero enables asynchronous mode.
	void SetAsync(int *ParaAsync);

	//Utility functions to prepare RSM command parameters.
	/// @brief Builds an XML attribute ID list from the currently selected grid rows.
	/// @param AttributeList Output: wstring populated with selected attribute IDs.
	void MakeSelectedRsmIdList(wstring &AttributeList);

	/// @brief Builds an XML attribute ID/value string from the current grid contents.
	/// @param AttributeList Output: wstring populated with attribute ID and value pairs.
	void MakeIdValueAttributeXml(wstring &AttributeList);

	//These functions directly manipulate the RSM grid control
	/// @brief Populates the RSM grid with attribute IDs parsed from an XML response.
	/// @param outXml BSTR XML string returned by a GetAll or GetNext command.
	/// @return TRUE if at least one attribute ID was added; FALSE otherwise.
	bool SetGridIDs(BSTR outXml);

	/// @brief Fills in attribute properties (name, type, value) in the RSM grid.
	/// @param outXml BSTR XML string from a Get or GetNext attribute-info response.
	void SetGridAttributes(BSTR outXml);

	/// @brief Updates the grid with data received from an asynchronous command response.
	/// @param outXml BSTR XML string from the asynchronous event payload.
	/// @return TRUE if the grid was updated successfully; FALSE otherwise.
	bool SetGridFromAsyncResponse(BSTR outXml);

	/// @brief Initialises the RSM attribute list control columns and default state.
	void InitAttribList();

	/// @brief Selects all rows in the RSM attribute grid.
	afx_msg void OnSelectAll();

	/// @brief Deselects all rows in the RSM attribute grid.
	afx_msg void OnClearAll();


	enum { IDD = IDD_RSM };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    
		
	DECLARE_MESSAGE_MAP()
	DECLARE_TAB_WINDOW(RSM)

public:

	/// @brief Retrieves and displays all RSM attribute IDs for the selected scanner.
	afx_msg void OnGetAllAttributeIDs();

	/// @brief Retrieves and displays detailed properties of the selected attribute IDs.
	afx_msg void OnGetAttributeInfo();

	/// @brief Retrieves the next page of attribute property information.
	afx_msg void OnGetNextAttributeInfo();


	//Issues RSM set/store commands
	/// @brief Sets the values of the selected RSM attributes on the scanner (non-persistent).
	afx_msg void OnSetAttribute();

	/// @brief Stores (persistently saves) the values of the selected RSM attributes.
	afx_msg void OnStoreAttribute();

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

private:

	int Async;
	wstring SelectedScannerID;
	CRsmListCtrl RsmGridControl;
	CBrush  m_brush;
};
