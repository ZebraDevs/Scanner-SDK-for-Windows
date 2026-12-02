/*******************************************************************************************
*
* ©2026 Zebra Technologies Corp. and/or its affiliates.
*
********************************************************************************************/

#pragma once
#include "afxcmn.h"
#include "resource.h"	


class CDadfScriptDlg : public CDialog
{
	DECLARE_DYNAMIC(CDadfScriptDlg)

public:

	/// @brief Constructs the CDadfScriptDlg dialog with a reference to the current ADF script source.
	/// @param rSource Reference to the CStringW holding the current Driver ADF script text.
	/// @param pParent Pointer to the parent window; NULL if there is no parent.
	CDadfScriptDlg(CStringW& rSource, CWnd* pParent = NULL);   
	virtual ~CDadfScriptDlg();

	enum { IDD = IDD_DadfScript };

protected:

	virtual void DoDataExchange(CDataExchange* pDX);    
	DECLARE_MESSAGE_MAP()

public:

	/// @brief Initializes the rich-text editor with the current ADF script source.
	/// @return TRUE if focus should be set automatically; FALSE if manually set.
	virtual BOOL OnInitDialog();

	/// @brief Discards any edits and closes the dialog without saving.
	afx_msg void OnClickCancel();

	/// @brief Saves the edited script back to the source string and closes the dialog.
	afx_msg void OnClickApply();

protected:

	CRichEditCtrl m_edit;
	CStringW&	  m_Source;

};
