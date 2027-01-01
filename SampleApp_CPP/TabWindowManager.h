/*******************************************************************************************
*
* ©2026 Zebra Technologies Corp. and/or its affiliates.
*
********************************************************************************************/
#pragma once

/***
	Synopsis:		A class used to simplify operations with Tabbed Windows and factor out Windows
					specific stuff which might get in the way of understanding CoreScanner API
					usage.

	Assumptions:	Each Dialog window that constitutes a tab should expose:
					1. It's resource ID with enum name IDD
					2. A class method GetClassString() which returns the Tab Heading
					3. A GetTabManager method which returns a reference to this instance

	Author:			VRQW74
	Date:			13th July 2010
***/

class CTabWindowManager : public CTabCtrl
{
	DECLARE_MESSAGE_MAP()

public:
	/// @brief Default constructor.
	CTabWindowManager() : m_TabIndex(0), m_pParentWnd(0)
	{
	}
	~CTabWindowManager();

	/// @brief Creates a dialog of type T, adds it as a tab, and registers it in the internal map.
	/// @tparam T      The dialog class type; must expose IDD and GetClassString().
	/// @param pParentWindow Pointer to the parent window that owns the tab control.
	/// @param DlgClass      Optional existing dialog instance; a new one is created if NULL.
	template <typename T> void SetTabClass(CWnd* pParentWindow, T* DlgClass = 0)
	{
		m_pParentWnd = pParentWindow;
		if(DlgClass == 0)
			DlgClass = new T;
		DlgClass->Create(T::IDD, pParentWindow);
		TCITEM tabItem;
		tabItem.mask = TCIF_TEXT;
		tabItem.pszText = DlgClass->GetClassString();
		InsertItem(m_TabIndex, &tabItem);
		TABINFO info;
		info.TabDlg = (CDialog*)DlgClass;
		info.TabDlgIndex = m_TabIndex++;
		m_DlgMap[T::IDD] = info;
	}
	/// @brief Shows the tab page at the given zero-based tab index, hiding all others.
	/// @param TabIndex Zero-based index of the tab to show.
	void ShowTab(int TabIndex)
	{
		int TabDlgID;
		TABINFO TabInfo;
		POSITION pos = m_DlgMap.GetStartPosition();
		while (pos != NULL)
		{
			m_DlgMap.GetNextAssoc( pos, TabDlgID, TabInfo );
			if(TabInfo.TabDlgIndex == TabIndex)
			{
				CPoint pt;
				CalculatePagePosition(pt);
				TabInfo.TabDlg->SetWindowPos(&wndTop, pt.x,	pt.y, 0, 0, SWP_NOSIZE|SWP_SHOWWINDOW);
				SetCurSel(TabInfo.TabDlgIndex);
			}
			else
				TabInfo.TabDlg->ShowWindow(SW_HIDE);
		}
	}
	/// @brief Shows the tab page associated with the specified dialog class type, hiding all others.
	/// @tparam T The dialog class type whose tab should be shown.
	/// @param TabClass Ignored; used only for template type deduction.
	template <typename T> void ShowTab(T* TabClass = 0)
	{
		int TabDlgID;
		TABINFO TabInfo;
		POSITION pos = m_DlgMap.GetStartPosition();
		while (pos != NULL)
		{
			m_DlgMap.GetNextAssoc( pos, TabDlgID, TabInfo );
			T* p = (T*)TabInfo.TabDlg;
			if(TabDlgID == T::IDD)
			{
				CPoint pt;
				CalculatePagePosition(pt);
				p->SetWindowPos(&wndTop, pt.x,	pt.y, 0, 0, SWP_NOSIZE|SWP_SHOWWINDOW);
				SetCurSel(TabInfo.TabDlgIndex);
			}
			else
				p->ShowWindow(SW_HIDE);
		}
	}

	/// @brief Returns a typed reference to the dialog instance for the given tab class type.
	/// @tparam T The dialog class type to retrieve.
	/// @param TabClass Ignored; used only for template type deduction.
	/// @return Reference to the dialog instance of type T.
	template <typename T> T& GetTabDlg(T* TabClass = 0)
	{
		return *((T*)(m_DlgMap[T::IDD].TabDlg));
	}

	/// @brief Handles a tab-selection change notification and shows the newly selected tab.
	/// @param pNMHDR  Pointer to the notification message header.
	/// @param pResult Pointer to the message result value.
	/// @return TRUE if the message was handled.
	afx_msg BOOL OnTabChange(NMHDR *pNMHDR, LRESULT *pResult);

private:
	/// @brief Computes the client-area position at which tab page dialogs should be placed.
	/// @param pt Output: CPoint populated with the calculated x/y offset.
	void CalculatePagePosition(CPoint& pt);

private:

	typedef struct _TABINFO
	{
		int TabDlgIndex;
		CDialog* TabDlg;

	} TABINFO;

	CMap<int, int, TABINFO, TABINFO> m_DlgMap;
	int m_TabIndex;
	CWnd *m_pParentWnd;
};
