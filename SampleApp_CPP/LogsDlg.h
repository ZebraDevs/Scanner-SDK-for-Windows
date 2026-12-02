/*******************************************************************************************
*
* ©2026 Zebra Technologies Corp. and/or its affiliates.
*
********************************************************************************************/

#pragma once
#include "ScannerCommands.h"
#include "afxwin.h"
#include "EmbeddedBrowser.h"


class CLogsDlg : public CDialog
{
	DECLARE_DYNAMIC(CLogsDlg)

public:
	/// @brief Constructs the CLogsDlg dialog.
	/// @param pParent Pointer to the parent window; NULL if there is no parent.
	CLogsDlg(CWnd* pParent = NULL);   
	virtual ~CLogsDlg();

	/// @brief Appends a plain wstring result message to the result log text field.
	/// @param result wstring containing the message to display.
	void ShowResult(wstring result);

	/// @brief Parses and appends an XML command response to the XML log text field.
	/// @param outXml BSTR XML string from a scanner command response.
	void ShowOutXml(BSTR outXml);

	enum { IDD = IDD_Logs };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);   

	DECLARE_MESSAGE_MAP()
	DECLARE_TAB_WINDOW(Logs)

public:
	/// @brief Clears all entries from the event result log.
	afx_msg void OnClearEventLog();

	/// @brief Clears all entries from the XML response log.
	afx_msg void OnClearXmlLog();

	/// @brief Appends a formatted CString result to the result log.
	/// @param result Reference to a CString containing the result text to append.
	void UpdateResults(CString& result);

	/// @brief Appends a status-code and command-name entry to the result log.
	/// @param status Long integer status code from the CoreScanner API.
	/// @param Cmd    Wide string name of the command that was executed.
	void DisplayResult(long status, wchar_t* Cmd);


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

	CEdit txtResultLog;

private:
	CBrush  m_brush;
	int m_Count;
public:
	CEdit m_editLogs;
};
