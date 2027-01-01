/*******************************************************************************************
*
* ©2026 Zebra Technologies Corp. and/or its affiliates.
*
********************************************************************************************/
#pragma once
#include "afxcmn.h"
#include "resource.h"	

/***
	Synopsis:		A class used to simplify operations with a Tree control and Image List used to
					describe Device Topology information. To support more scanners add the related
					icons to the project in the format "scannermodel.ico" and include them into the
					m_ResNames map.

	Author:			VRQW74
	Date:			13th July 2010
***/

class CDeviceTree : public CTreeCtrl
{
public:

	#define UNKNOWN_SCANNER_INDEX	0
	#define UNKNOWN_CRADLE_INDEX	1
	#define CRADLE_INDEX			2

	CDeviceTree()
	{
	}

	/// @brief Inserts a device node at the given depth in the topology tree.
	/// @param depth    One-based depth level; 1 inserts at the root.
	/// @param LeafText Display text for the new node (typically scanner model or type).
	void AddLeaf(int depth, LPCTSTR LeafText)
	{
		HTREEITEM hParent, hTreeNode;
		int ImageIndex = 0; // Default image for all scanners.
		
		BOOL status = m_TreeMap.Lookup(depth - 1, hParent);
		if(status == 0)
		{
			hTreeNode = InsertItem(LeafText, ImageIndex, ImageIndex, TVI_ROOT);
			if(m_hRoot == 0) m_hRoot = hTreeNode;
		}
		else
		{
			hTreeNode = InsertItem(LeafText, ImageIndex, ImageIndex, hParent, TVI_LAST);
			SetItemImage(hParent, 0, 0);
		}
		m_TreeMap[depth] = hTreeNode;
	}

	/// @brief Loads device icons from the application resources and attaches them to the tree.
	void SetDeviceIcons()
	{
		m_ImageList.Create(32, 32, ILC_COLOR32, 0, 1);
		HICON h = (HICON)::LoadImage(AfxGetInstanceHandle(), MAKEINTRESOURCE(IDI_TOPOLOGY), IMAGE_ICON, 32, 32, LR_DEFAULTCOLOR);
		m_ImageList.Add(h);
		DestroyIcon(h);
		SetImageList(&m_ImageList, TVSIL_NORMAL);
	}

private:

	HTREEITEM m_hRoot;
	CImageList m_ImageList;
	CMap<int, int, HTREEITEM, HTREEITEM> m_TreeMap;
};


// CTopologyDlg dialog
class CTopologyDlg : public CDialog
{
	DECLARE_DYNAMIC(CTopologyDlg)

public:
	/// @brief Constructs the CTopologyDlg dialog.
	/// @param pParent Pointer to the parent window; NULL if there is no parent.
	CTopologyDlg(CWnd* pParent = NULL);   
	virtual ~CTopologyDlg();

	/// @brief Stores the topology XML string that will be parsed on dialog initialisation.
	/// @param xml BSTR XML string returned by the GetDevTopology command.
	void SetXML(BSTR xml)
	{
		m_XML = SysAllocString(xml);
	}

	enum { IDD = IDD_TOPOLOGY };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    

	DECLARE_MESSAGE_MAP()
public:
	/// @brief Initializes the tree control by parsing the stored topology XML.
	/// @return TRUE if focus should be set automatically; FALSE if manually set.
	virtual BOOL OnInitDialog();

private:
	CDeviceTree m_Tree;
	BSTR m_XML;

	/// @brief Handles the dialog close button to destroy the window.
	afx_msg void OnClose();

	/// @brief Parses the topology XML and populates the device tree control.
	void Process();
};
