/*******************************************************************************************
*
* ©2026 Zebra Technologies Corp. and/or its affiliates.
*
********************************************************************************************/
#pragma once
#include "ScannerCommands.h"
#include "afxwin.h"
#include "EmbeddedBrowser.h"

// CScaleDlg dialog

class CScaleDlg : public CDialog
{
	DECLARE_DYNAMIC(CScaleDlg)

public:
	/// @brief Constructs the CScaleDlg dialog.
	/// @param pParent Pointer to the parent window; NULL if there is no parent.
	CScaleDlg(CWnd* pParent = NULL);   
	virtual ~CScaleDlg();

	/// @brief Sets the ID of the currently selected scanner.
	/// @param ScannerID Pointer to a wstring containing the scanner ID.
	void SetScannerID(wstring * ScannerID);
	wstring SelectedScannerID;
	int Async;

	/// @brief Configures synchronous or asynchronous command execution mode.
	/// @param ParaAsync Pointer to an integer flag; non-zero enables asynchronous mode.
	void SetAsync(int *ParaAsync);
// Dialog Data
	enum { IDD = IDD_Scale };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
	DECLARE_TAB_WINDOW(Scale)
public:
	/// @brief Sends a read-weight command to the selected scale scanner and updates the UI.
	afx_msg void OnBnClickedButtonReadweight();

	/// @brief Sends a zero-scale (tare) command to the selected scale scanner.
	afx_msg void OnBnClickedButtonZeroscale();

	/// @brief Sends a scale-reset command to restore the scale to its default state.
	afx_msg void OnBnClickedButtonScalereset();
	
	CStatic m_statWeight;		// Weight value in Kilograms or pounds
	CStatic m_statWeightUnit;	// Weight unit is KG or LB
	CStatic m_statStatusDesc;	// Status Description

	/// @brief Custom control-color handler used for themed dialog background rendering.
	/// @param pDC  Device context for the control being drawn.
	/// @param pWnd Pointer to the control window.
	/// @param nCtlColor Control type identifier.
	/// @return Handle to the brush used to paint the control background.
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);

private:
	CBrush  m_brush;
};
