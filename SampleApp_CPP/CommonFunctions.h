#pragma once
#include "afxwin.h"
#include "afxcmn.h"
#include <msxml.h>
#include <iostream>
#include "ScannerList.h"

using namespace std;


class CCommonFunctions
{
public:
	CCommonFunctions(void);

	/// @brief Parses attribute XML and populates the list control with attribute IDs.
	/// @param outXml XML string containing the attribute data returned by a scanner command.
	/// @param pList  Pointer to the list control to populate.
	/// @return TRUE if parsing and population succeeded; FALSE otherwise.
	static bool ShowAttributes(BSTR outXml,CScannerListCtrl *pList);

	/// @brief Parses attribute property XML and populates the list control with details.
	/// @param outXml XML string containing attribute property data.
	/// @param pList  Pointer to the list control to populate.
	/// @param Next   Optional offset used when retrieving the next page of attributes (default 0).
	static void ShowAttribProperties(BSTR outXml,CScannerListCtrl *pList, int Next = 0);

	/// @brief Parses command output XML and displays the results in the list control.
	/// @param outXml XML string containing the command response.
	/// @param pList  Pointer to the list control to populate.
	/// @return TRUE if output was parsed and shown successfully; FALSE otherwise.
	static bool ShowOutput(BSTR outXml,CScannerListCtrl *pList);

	/// @brief Parses RMD progress XML and extracts update status details.
	/// @param strXml     XML string from the RMD event payload.
	/// @param nMax       Output: maximum progress value.
	/// @param nProgress  Output: current progress value.
	/// @param sStatus    Output: human-readable status description.
	/// @param csScannerID Output: ID of the scanner being updated.
	static void ReadRMDXml(BSTR strXml, int * nMax, int * nProgress, wstring * sStatus, wstring * csScannerID);

	/// @brief Creates and returns a new COM-based XML DOM document instance.
	/// @return Pointer to the IXMLDOMDocument interface; caller is responsible for releasing it.
	static IXMLDOMDocument * DomFromCOM();

	~CCommonFunctions(void);


};
