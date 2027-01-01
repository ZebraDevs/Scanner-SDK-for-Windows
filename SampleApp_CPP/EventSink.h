/*******************************************************************************************
*
* ©2026 Zebra Technologies Corp. and/or its affiliates.
*
********************************************************************************************/
#pragma once
#include "ScannerSDKSampleAppDlg.h"


class CEventSink : public CCmdTarget
{
	DECLARE_DYNAMIC(CEventSink)

public:
	CScannerSDKSampleAppDlg * AppBridge;

	/// @brief Default constructor.
	CEventSink();

	/// @brief Constructs a CEventSink and binds it to the main application dialog.
	/// @param ParaAppBridge Pointer to the main application dialog used to route events.
	CEventSink(CScannerSDKSampleAppDlg *ParaAppBridge);
	virtual ~CEventSink();

	/// @brief Called by the COM framework when the final reference to this object is released.
	virtual void OnFinalRelease();

	/// @brief Receives the response to a previously issued scanner command.
	/// @param status          Short integer status code of the command result.
	/// @param scanCmdResponse BSTR XML string containing the command response details.
	void onScanCmdResponseEvent(short status, BSTR scanCmdResponse);

	/// @brief Receives decoded barcode scan data from the scanner.
	/// @param reserved Reserved field; currently unused.
	/// @param scanData BSTR XML string containing the decoded scan data.
	void onScanDataEvent(short reserved, BSTR scanData);

	/// @brief Receives a live video frame from the scanner.
	/// @param eventType   SHORT value indicating the type of video event.
	/// @param size        LONG size in bytes of the video data buffer.
	/// @param sfvideoData Pointer to a VARIANT containing the raw video frame bytes.
	/// @param pScannerData Pointer to a BSTR with additional scanner metadata.
	void onVideoEvent(SHORT eventType, LONG size, VARIANT *sfvideoData, BSTR* pScannerData);

	/// @brief Receives a captured image from the scanner.
	/// @param eventType   SHORT value indicating the type of image event.
	/// @param size        LONG size in bytes of the image data buffer.
	/// @param imageFormat SHORT value indicating the image format (e.g., JPEG, BMP).
	/// @param sfImageData Pointer to a VARIANT containing the raw image bytes.
	/// @param pScannerData Pointer to a BSTR with additional scanner metadata.
	void onImageEvent(SHORT eventType, LONG size, SHORT imageFormat, VARIANT *sfImageData, BSTR* pScannerData);

	/// @brief Receives a parameter barcode image captured by the scanner.
	/// @param eventType   SHORT value indicating the event type.
	/// @param size        LONG size in bytes of the image data buffer.
	/// @param imageFormat SHORT value indicating the image format.
	/// @param sfImageData Pointer to a VARIANT containing the raw image bytes.
	/// @param pData       Pointer to a BSTR with additional scanner metadata.
    void onParameterBarcodeEvent(SHORT eventType, LONG size,SHORT imageFormat,VARIANT *sfImageData,BSTR* pData);

	/// @brief Receives plug-and-play attach or detach notifications.
	/// @param eventType Short integer indicating attach (1) or detach (2).
	/// @param ppnpData  BSTR XML payload describing the scanner that attached or detached.
	void onPNPEvents(short eventType, BSTR ppnpData); 

	/// @brief Receives a notification event from the scanner (e.g., mode change).
	/// @param scannerMode Short integer indicating the new scanner operating mode.
	/// @param pScannerData BSTR XML payload with additional scanner details.
	void onScannerNotificationEvent(short scannerMode, BSTR pScannerData); 

	/// @brief Receives a Remote Management Download (RMD) progress event.
	/// @param eventType Short integer indicating the RMD event phase.
	/// @param eventData BSTR XML payload with RMD progress details.
	void onScanRMDEvent(short eventType, BSTR eventData);

	/// @brief Receives an I/O notification from the scanner hardware.
	/// @param type Short integer identifying the I/O notification type.
	/// @param data Unsigned byte carrying the I/O notification payload.
	void onIONotificationEvent(short type, unsigned char data);

	/// @brief Receives a binary data payload (e.g., document capture image) from the scanner.
	/// @param eventType    SHORT value indicating the binary data event type.
	/// @param size         LONG size in bytes of the data buffer.
	/// @param dataFormat   SHORT value indicating the binary data format.
	/// @param sfImageData  Pointer to a VARIANT containing the raw binary bytes.
	/// @param pScannerData Pointer to a BSTR with additional scanner metadata.
	void OnBinaryDataEvent(SHORT eventType, LONG size, SHORT dataFormat, VARIANT *sfImageData, BSTR* pScannerData);

protected:
	DECLARE_MESSAGE_MAP()
	DECLARE_DISPATCH_MAP()
	DECLARE_INTERFACE_MAP()
};


