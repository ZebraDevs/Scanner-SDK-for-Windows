/*******************************************************************************************
*
* ©2026 Zebra Technologies Corp. and/or its affiliates.
*
********************************************************************************************/
#pragma once
#include "ScannerCommands.h"
#include "afxwin.h"

#include <GdiPlus.h>
using namespace Gdiplus;

/***
Class:		 CRender
Description: Image and Video Rendering helper class based on GDI+
Author:		 VRQW74
***/
class CRender
{
	static const long GLOBAL_MEM = 2*1024*1024; //Global memory = 2MB (Guessestimate!)

public:

	CRender() : m_State(true), m_pGraphics(0)
	{
		m_LargeInt.QuadPart = 0;
		
		m_hGlobal = GlobalAlloc(GMEM_MOVEABLE|GMEM_NODISCARD, GLOBAL_MEM);
		if(m_hGlobal == NULL)
		{
			m_State = false;
			return;
		}
		HRESULT hr = CreateStreamOnHGlobal(m_hGlobal, TRUE, &m_pStrm);
		if(hr != S_OK || m_pStrm == 0)
		{
			m_State = false;
			m_pStrm = 0;
			return;
		}
		GdiplusStartupInput gdiplusStartupInput;
		Status sta = GdiplusStartup(&m_gdiplusToken, &gdiplusStartupInput, NULL);
		if(sta != Ok)
		{
			m_State = false;
			return;
		}
	}

	~CRender()
	{
		if(m_pGraphics)
		{
			delete m_pGraphics;
			m_pGraphics = 0;
		}
		
		GdiplusShutdown(m_gdiplusToken);

		if(m_pStrm)
		{
			m_pStrm->Release();
			m_pStrm = 0;
		}
		if(m_hGlobal)
			GlobalFree(m_hGlobal);
	}

	/// @brief Attaches the renderer to a CStatic control and prepares the GDI+ Graphics context.
	/// @param ctrl Reference to the CStatic picture control to render into.
	void Attach(CStatic &ctrl)
	{
		ctrl.GetClientRect(&m_rcStatic);
		m_pGraphics = new Graphics(ctrl.GetDC()->m_hDC);
		if(m_pGraphics == 0)
			m_State = false;
	}

	/// @brief Decodes and draws an image from a raw byte buffer into the attached control.
	///        The image is scaled down to fit while preserving its aspect ratio.
	/// @param MediaBuffer Pointer to the raw image byte buffer (e.g., JPEG or BMP data).
	/// @param BufferSize  Size in bytes of MediaBuffer.
	void Render(LPBYTE MediaBuffer, LONG BufferSize)
	{
		if(m_State)
		{
			HRESULT hr = m_pStrm->Seek(m_LargeInt, STREAM_SEEK_SET, NULL);
			if(hr != S_OK) return;
			hr = m_pStrm->Write(MediaBuffer, (ULONG)BufferSize, NULL);
			if(hr != S_OK) return;
			hr = m_pStrm->Seek(m_LargeInt, STREAM_SEEK_SET, NULL);
			if(hr != S_OK) return;

			Image *pImage = new Image(m_pStrm);
			if(pImage == 0) return;
			if(pImage->GetHeight() < UINT(m_rcStatic.Height()) && pImage->GetWidth() < UINT(m_rcStatic.Width()))
			{
				Status sta = m_pGraphics->DrawImage(pImage, 0, 0);
			}
			else
			{
				double scaleFactor = min(((double)m_rcStatic.Width() / pImage->GetWidth()), ((double)m_rcStatic.Height() / pImage->GetHeight())); //scale down image 
				int newWidth = pImage->GetWidth() * scaleFactor; //determine height and width without affecting aspect ratio
				int newHeight = pImage->GetHeight() * scaleFactor;
				int remainWidth = m_rcStatic.Width() - newWidth;// get reamining width and height to get the new starting point of the image to center in the bounding box
				int remainHeight = m_rcStatic.Height() - newHeight;
				Status sta = m_pGraphics->DrawImage(pImage, remainWidth / 2, remainHeight / 2, newWidth, newHeight);
			}
			
			delete pImage;
		}
	}

	/// @brief Clears the rendering surface by filling it with a solid white background.
	void ClearImage()
	{
		Color cc(0xFF,0xFF,0xFF);
		m_pGraphics->Clear(cc);
	}

private: 

	bool m_State{ true };
	HGLOBAL m_hGlobal;
	ULONG_PTR m_gdiplusToken ;
	IStream *m_pStrm ;
	CRect m_rcStatic;
	Graphics* m_pGraphics{ 0 };
	LARGE_INTEGER m_LargeInt;

};

//Simple struct to store image data for saving cached images.
typedef struct _IMAGE_DATA
{
	LPBYTE ImageData;
	DWORD  ImageSize;

} IMAGE_DATA;


//Image Video Dialog Handling
class CImageVideoDlg : public CDialog
{
	DECLARE_DYNAMIC(CImageVideoDlg)

public:

	/// @brief Constructs the CImageVideoDlg dialog.
	/// @param pParent Pointer to the parent window; NULL if there is no parent.
	CImageVideoDlg(CWnd* pParent = NULL);   
	virtual ~CImageVideoDlg();

	/// @brief Sets the ID of the currently selected scanner.
	/// @param ScannerID Pointer to a wstring containing the scanner ID.
	void SetScannerID(wstring * ScannerID);

	/// @brief Configures synchronous or asynchronous command execution mode.
	/// @param ParaAsync Pointer to an integer flag; non-zero enables asynchronous mode.
	void SetAsync(int *ParaAsync);

	/// @brief Enables or disables the Abort Transfer button.
	/// @param bState TRUE to enable the button; FALSE to disable it.
	void SetAbortFirmwareState(BOOL bState);


	enum { IDD = IDD_ImageVideo };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);

	void ClearImageCache()
	{
		if(m_ImageData.ImageData)
		{
			delete[] m_ImageData.ImageData;
			m_ImageData.ImageData = 0;
		}
		m_ImageData.ImageSize = 0;
	}

	void GetImageType(CString &Ext, CString &Filter);

	DECLARE_MESSAGE_MAP()
	DECLARE_TAB_WINDOW(Image/Video)

public:
	/// @brief Sends a capture-image command to the selected scanner.
	afx_msg void OnImage();

	/// @brief Sends a capture-video command to the selected scanner.
	afx_msg void OnVideo();

	/// @brief Sends an abort-image-transfer command to stop an in-progress capture.
	afx_msg void OnAbortTransfer();

	/// @brief Selects JPEG as the capture image format.
	afx_msg void OnSelectJPG();

	/// @brief Selects TIFF as the capture image format.
	afx_msg void OnSelectTIFF();

	/// @brief Selects BMP as the capture image format.
	afx_msg void OnSelectBMP();

	/// @brief Enables the video viewfinder mode on the scanner.
	afx_msg void OnSelectViewFinder();

	/// @brief Opens a save-file dialog and writes the cached image to disk.
	afx_msg void OnClickSaveImage();

	/// @brief Switches the scanner back to standard barcode scanning mode.
	afx_msg void OnClickSetBarcodeMode();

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

	/// @brief Renders a received image frame into the picture control.
	/// @param MediaBuffer Pointer to the raw image byte buffer.
	/// @param BufferSize  Size in bytes of MediaBuffer.
	void OnImageCapture(LPBYTE MediaBuffer, LONG BufferSize);

	/// @brief Renders a received video frame into the picture control.
	/// @param MediaBuffer Pointer to the raw video frame byte buffer.
	/// @param BufferSize  Size in bytes of MediaBuffer.
	void OnVideoCapture(LPBYTE MediaBuffer, LONG BufferSize);

private:
	CStatic m_PicControl;
	CRender m_RenderEngine;
	CBrush  m_brush;
	CButton RdTIFF;
	CButton RdBMP;
	CButton RdJPG;
	CButton chkVideoViewFinderEnable;
	wstring SelectedScannerID;
	int Async;

	IMAGE_DATA m_ImageData;


};
