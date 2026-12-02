/*******************************************************************************************
*
* ©2026 Zebra Technologies Corp. and/or its affiliates.
*
********************************************************************************************/
#pragma once

//#include "..\..\..\..\Common\Includes\_CoreScanner_i.c"
#include "_CoreScanner_i.c"
//#include "..\..\..\..\Common\Includes\_CoreScanner.h"
#include "_CoreScanner.h"
#include "sampledef.h"
#include "ScannerSDKSampleAppDlg.h"
#include <string>
#include "EventSink.h"
#include <vector>

using namespace std;


class CScannerCommands : public CCmdTarget
{
    DECLARE_DYNAMIC(CScannerCommands)

public:
    /// @brief Default constructor.
    CScannerCommands();

    /// @brief Constructs CScannerCommands and binds it to the main application dialog.
    /// @param ParaAppDialog Pointer to the main application dialog for UI callbacks.
    CScannerCommands(CScannerSDKSampleAppDlg * ParaAppDialog);
    virtual ~CScannerCommands();

protected:
    DECLARE_MESSAGE_MAP()


public:
    /// @brief Creates the CoreScanner COM instance and initialises the scanner interface.
    /// @return S_OK (0) on success, or a COM error code on failure.
    long cmdCreateInstance(void);

    /// @brief Destroys the CoreScanner COM instance and releases all associated resources.
    void cmdDestroyInstance();

    /// @brief Opens the CoreScanner session for one or more scanner protocol types.
    /// @param scannerTypes Array of SHORT values identifying the scanner types to open.
    /// @param count        Number of entries in the scannerTypes array.
    /// @param Status       Output: status code returned by the CoreScanner API.
    /// @return S_OK on success, or an error code on failure.
    long cmdOpen(SHORT [],SHORT,long *Status);

    /// @brief Closes the current CoreScanner session.
    /// @param Status Output: status code returned by the CoreScanner API.
    /// @return S_OK on success, or an error code on failure.
    long cmdClose(long *Status);

    /// @brief Discovers all scanners currently connected to the host.
    /// @param outXml Output: BSTR XML string listing discovered scanners.
    /// @param Status Output: status code returned by the CoreScanner API.
    /// @return S_OK on success, or an error code on failure.
    long cmdDiscover(BSTR *,long *Status);

    /// @brief Retrieves all RSM attribute IDs for the specified scanner.
    /// @param ScannerID Scanner ID string targeting the desired scanner.
    /// @param outXml    Output: BSTR XML string with the full attribute ID list.
    /// @param Async     Non-zero to execute asynchronously; zero for synchronous.
    /// @param Status    Output: status code returned by the CoreScanner API.
    /// @return S_OK on success, or an error code on failure.
    long cmdGetAll(wstring,BSTR *,int,long *Status);

    /// @brief Retrieves the next page of RSM attribute IDs following a previous GetAll call.
    /// @param ScannerID     Scanner ID string targeting the desired scanner.
    /// @param AttributeList Continuation token / attribute ID list from the previous call.
    /// @param outXml        Output: BSTR XML string with the next set of attribute IDs.
    /// @param Async         Non-zero to execute asynchronously; zero for synchronous.
    /// @param Status        Output: status code returned by the CoreScanner API.
    /// @return S_OK on success, or an error code on failure.
    long cmdGetNext(wstring,wstring,BSTR * outXml,int,long *Status);

    /// @brief Retrieves the values of specified RSM attributes for a scanner.
    /// @param ScannerID     Scanner ID string targeting the desired scanner.
    /// @param AttributeList Comma-separated or XML list of attribute IDs to retrieve.
    /// @param outXml        Output: BSTR XML string with attribute values.
    /// @param Async         Non-zero to execute asynchronously; zero for synchronous.
    /// @param Status        Output: status code returned by the CoreScanner API.
    /// @return S_OK on success, or an error code on failure.
    long cmdGet(wstring,wstring,BSTR * outXml,int,long *Status);

    /// @brief Executes a custom scanner command identified by a numeric command ID.
    /// @param nCmdID   Numeric identifier of the CoreScanner command to execute.
    /// @param ScannerID Scanner ID string targeting the desired scanner.
    /// @param outXml   Output: BSTR XML string with the command response.
    /// @param Async    Non-zero to execute asynchronously; zero for synchronous.
    /// @param Status   Output: status code returned by the CoreScanner API.
    /// @return S_OK on success, or an error code on failure.
    long cmdExecute(DWORD nCmdID,wstring,BSTR * outXml,int,long *Status);

    /// @brief Commands the scanner to emit a beep tone.
    /// @param ScannerID  Scanner ID string targeting the desired scanner.
    /// @param BeepCode   XML or string code specifying the beep pattern.
    /// @param Async      Non-zero to execute asynchronously; zero for synchronous.
    /// @param Status     Output: status code returned by the CoreScanner API.
    /// @return S_OK on success, or an error code on failure.
    long cmdBeep(wstring,wstring,int,long *Status);

    /// @brief Commands the scanner pager motor to vibrate.
    /// @param ScannerID     Scanner ID string targeting the desired scanner.
    /// @param MotorParams   XML or string specifying vibration duration and pattern.
    /// @param Async         Non-zero to execute asynchronously; zero for synchronous.
    /// @param Status        Output: status code returned by the CoreScanner API.
    /// @return S_OK on success, or an error code on failure.
    long cmdPagerMotor(wstring, wstring, int, long *Status);

    /// @brief Registers a set of scanner events to receive notifications.
    /// @param EventMask Bitmask of event types to register (e.g., PNP, scan data).
    /// @param ScannerID Scanner ID string; empty string registers for all scanners.
    /// @param Status    Output: status code returned by the CoreScanner API.
    /// @return S_OK on success, or an error code on failure.
    long cmdRegisterEvents(int,wstring,long *Status);

    /// @brief Unregisters previously registered scanner event notifications.
    /// @param EventMask Bitmask of event types to unregister.
    /// @param ScannerID Scanner ID string; empty string unregisters for all scanners.
    /// @param Status    Output: status code returned by the CoreScanner API.
    /// @return S_OK on success, or an error code on failure.
    long cmdUnRegisterEvents(int,wstring,long *Status);

    /// @brief Sets (temporarily) one or more RSM attributes on the specified scanner.
    /// @param ScannerID     Scanner ID string targeting the desired scanner.
    /// @param AttributeList XML string containing attribute IDs and their new values.
    /// @param Async         Non-zero to execute asynchronously; zero for synchronous.
    /// @param Status        Output: status code returned by the CoreScanner API.
    /// @return S_OK on success, or an error code on failure.
    long cmdSet(wstring,wstring,int,long *Status);

    /// @brief Stores (permanently persists) one or more RSM attributes on the scanner.
    /// @param ScannerID     Scanner ID string targeting the desired scanner.
    /// @param AttributeList XML string containing attribute IDs and their values to store.
    /// @param Async         Non-zero to execute asynchronously; zero for synchronous.
    /// @param Status        Output: status code returned by the CoreScanner API.
    /// @return S_OK on success, or an error code on failure.
    long cmdStore(wstring,wstring,int,long *Status);

    /// @brief Sends a reboot command to the specified scanner.
    /// @param ScannerID Scanner ID string targeting the desired scanner.
    /// @param Async     Non-zero to execute asynchronously; zero for synchronous.
    /// @param Status    Output: status code returned by the CoreScanner API.
    /// @return S_OK on success, or an error code on failure.
    long cmdReboot(wstring,int,long *Status);

    /// @brief Disconnects the specified Bluetooth scanner from the host.
    /// @param ScannerID Scanner ID string targeting the desired scanner.
    /// @param Async     Non-zero to execute asynchronously; zero for synchronous.
    /// @param Status    Output: status code returned by the CoreScanner API.
    /// @return S_OK on success, or an error code on failure.
    long cmdDisconnect(wstring,int,long *Status);

    /// @brief Claims exclusive ownership of the specified scanner for this application.
    /// @param ScannerID Scanner ID string targeting the desired scanner.
    /// @param Async     Non-zero to execute asynchronously; zero for synchronous.
    /// @param Status    Output: status code returned by the CoreScanner API.
    /// @return S_OK on success, or an error code on failure.
    long cmdClaim(wstring,int,long *Status);

    /// @brief Releases a previously claimed scanner back to shared ownership.
    /// @param ScannerID Scanner ID string targeting the desired scanner.
    /// @param Async     Non-zero to execute asynchronously; zero for synchronous.
    /// @param Status    Output: status code returned by the CoreScanner API.
    /// @return S_OK on success, or an error code on failure.
    long cmdRelease(wstring,int,long *Status);

    /// @brief Enables scanning on the specified scanner.
    /// @param ScannerID Scanner ID string targeting the desired scanner.
    /// @param Async     Non-zero to execute asynchronously; zero for synchronous.
    /// @param Status    Output: status code returned by the CoreScanner API.
    /// @return S_OK on success, or an error code on failure.
    long cmdEnable(wstring,int,long *Status);

    /// @brief Disables scanning on the specified scanner.
    /// @param ScannerID Scanner ID string targeting the desired scanner.
    /// @param Async     Non-zero to execute asynchronously; zero for synchronous.
    /// @param Status    Output: status code returned by the CoreScanner API.
    /// @return S_OK on success, or an error code on failure.
    long cmdDisable(wstring,int,long *Status);

    /// @brief Turns off the aiming beam on the specified scanner.
    /// @param ScannerID Scanner ID string targeting the desired scanner.
    /// @param Async     Non-zero to execute asynchronously; zero for synchronous.
    /// @param Status    Output: status code returned by the CoreScanner API.
    /// @return S_OK on success, or an error code on failure.
    long cmdAimOff(wstring,int,long *Status);

    /// @brief Turns on the aiming beam on the specified scanner.
    /// @param ScannerID Scanner ID string targeting the desired scanner.
    /// @param Async     Non-zero to execute asynchronously; zero for synchronous.
    /// @param Status    Output: status code returned by the CoreScanner API.
    /// @return S_OK on success, or an error code on failure.
    long cmdAimOn(wstring,int,long *Status);

    /// @brief Turns on an LED indicator on the specified scanner.
    /// @param ScannerID Scanner ID string targeting the desired scanner.
    /// @param LEDCode   XML or string code identifying which LED to activate.
    /// @param Async     Non-zero to execute asynchronously; zero for synchronous.
    /// @param Status    Output: status code returned by the CoreScanner API.
    /// @param p         Pointer to the SCANNER struct for the target scanner.
    /// @return S_OK on success, or an error code on failure.
    long cmdLED(wstring,wstring,int,long *Status,SCANNER* p);

    /// @brief Turns off an LED indicator on the specified scanner.
    /// @param ScannerID Scanner ID string targeting the desired scanner.
    /// @param LEDCode   XML or string code identifying which LED to deactivate.
    /// @param Async     Non-zero to execute asynchronously; zero for synchronous.
    /// @param Status    Output: status code returned by the CoreScanner API.
    /// @param p         Pointer to the SCANNER struct for the target scanner.
    /// @return S_OK on success, or an error code on failure.
    long cmdLEDOff(wstring,wstring,int,long *Status,SCANNER* p);

    /// @brief Sets one or more scanner parameters using extended XML formatting.
    /// @param ScannerID     Scanner ID string targeting the desired scanner.
    /// @param AttributeList XML string with attribute IDs and values to set.
    /// @param Persistence   XML or string flag controlling parameter persistence.
    /// @param Async         Non-zero to execute asynchronously; zero for synchronous.
    /// @param Status        Output: status code returned by the CoreScanner API.
    /// @return S_OK on success, or an error code on failure.
    long cmdSetParametersEx(wstring,wstring,wstring,int,long *Status);

    /// @brief Sets the viewfinder window parameters on the specified scanner.
    /// @param ScannerID   Scanner ID string targeting the desired scanner.
    /// @param ParamList   XML or string specifying viewfinder window parameters.
    /// @param Persistence XML or string flag controlling parameter persistence.
    /// @param Async       Non-zero to execute asynchronously; zero for synchronous.
    /// @param Status      Output: status code returned by the CoreScanner API.
    /// @return S_OK on success, or an error code on failure.
    long cmdViewFinderParameter(wstring,wstring,wstring,int,long *Status);

    /// @brief Retrieves current parameter values from the specified scanner.
    /// @param ScannerID     Scanner ID string targeting the desired scanner.
    /// @param AttributeList XML or string list of attribute IDs to retrieve.
    /// @param Async         Non-zero to execute asynchronously; zero for synchronous.
    /// @param Status        Output: status code returned by the CoreScanner API.
    /// @return S_OK on success, or an error code on failure.
    long cmdGetParameters(wstring,wstring,int,long *Status);

    /// @brief Resets all scanner parameters to their factory default values.
    /// @param ScannerID Scanner ID string targeting the desired scanner.
    /// @param Async     Non-zero to execute asynchronously; zero for synchronous.
    /// @param Status    Output: status code returned by the CoreScanner API.
    /// @return S_OK on success, or an error code on failure.
    long cmdSetParaDefault(wstring,int,long *Status);

    /// @brief Sets scanner parameters with explicit persistence control using extended XML.
    /// @param ScannerID     Scanner ID string targeting the desired scanner.
    /// @param AttributeList XML string with attribute IDs and values to set.
    /// @param Persistence   XML or string flag specifying the persistence mode.
    /// @param Async         Non-zero to execute asynchronously; zero for synchronous.
    /// @param Status        Output: status code returned by the CoreScanner API.
    /// @return S_OK on success, or an error code on failure.
    long cmdSetParaPersistanceEx(wstring,wstring,wstring,int,long *Status);

    /// @brief Retrieves the scan capabilities supported by the specified scanner.
    /// @param ScannerID Scanner ID string targeting the desired scanner.
    /// @param outXml    Output: BSTR XML string listing scan capabilities.
    /// @param Async     Non-zero to execute asynchronously; zero for synchronous.
    /// @param Status    Output: status code returned by the CoreScanner API.
    /// @return S_OK on success, or an error code on failure.
    long cmdGetScanCapa(wstring,BSTR * outXml,int,long *Status);

    /// @brief Retrieves the CoreScanner SDK version information.
    /// @param outXml Output: BSTR XML string containing the SDK version details.
    /// @param Status Output: status code returned by the CoreScanner API.
    /// @return S_OK on success, or an error code on failure.
    long cmdGetScanSDKV(BSTR * outXml,int,long *Status);

    /// @brief Retrieves the device topology (scanner/cradle hierarchy) from the host.
    /// @param outXml Output: BSTR XML string representing the full device topology.
    /// @param Status Output: status code returned by the CoreScanner API.
    /// @return S_OK on success, or an error code on failure.
    long cmdGetDevTopology(BSTR * outXml,int,long *Status);

    /// @brief Initiates a firmware update for the specified scanner.
    /// @param ScannerID Scanner ID string targeting the desired scanner.
    /// @param FilePath  Full path to the firmware (.DAT/.scn) file to upload.
    /// @param Async     Non-zero to execute asynchronously; zero for synchronous.
    /// @param Status    Output: status code returned by the CoreScanner API.
    /// @param IsBulk    TRUE to use bulk USB transfer; FALSE for standard transfer.
    /// @return S_OK on success, or an error code on failure.
    long cmdUpdateFW(wstring,wstring,int,long *Status, bool IsBulk);

    /// @brief Uploads a configuration file to the specified scanner.
    /// @param ScannerID Scanner ID string targeting the desired scanner.
    /// @param FilePath  Full path to the configuration file to upload.
    /// @param Async     Non-zero to execute asynchronously; zero for synchronous.
    /// @param Status    Output: status code returned by the CoreScanner API.
    /// @return S_OK on success, or an error code on failure.
    long cmdUploadConfig(wstring, wstring, int, long* Status);

    /// @brief Aborts an in-progress firmware update for the specified scanner.
    /// @param ScannerID Scanner ID string targeting the desired scanner.
    /// @param Async     Non-zero to execute asynchronously; zero for synchronous.
    /// @param Status    Output: status code returned by the CoreScanner API.
    /// @return S_OK on success, or an error code on failure.
    long cmdUpdateFWAbort(wstring,int,long *Status);

    /// @brief Launches the newly flashed firmware on the specified scanner.
    /// @param ScannerID Scanner ID string targeting the desired scanner.
    /// @param Async     Non-zero to execute asynchronously; zero for synchronous.
    /// @param Status    Output: status code returned by the CoreScanner API.
    /// @return S_OK on success, or an error code on failure.
    long cmdStartNewFW(wstring,int,long *Status);

    /// @brief Switches the USB host mode (protocol) of the specified scanner.
    /// @param ScannerID   Scanner ID string targeting the desired scanner.
    /// @param HostMode    Target host mode identifier string.
    /// @param Silent      String flag; non-empty suppresses user prompts on the scanner.
    /// @param Permanent   String flag; non-empty makes the change permanent.
    /// @param Async       Non-zero to execute asynchronously; zero for synchronous.
    /// @param Status      Output: status code returned by the CoreScanner API.
    /// @return S_OK on success, or an error code on failure.
    long cmdSwitchHostMode(wstring, wstring, wstring, wstring, int, long *Status);

    /// @brief Switches the host mode of an SSI-CDC scanner.
    /// @param ScannerID  Scanner ID string targeting the desired scanner.
    /// @param HostMode   Target host mode identifier string.
    /// @param ModeParams Additional mode parameters string.
    /// @param Async      Non-zero to execute asynchronously; zero for synchronous.
    /// @param Status     Output: status code returned by the CoreScanner API.
    /// @return S_OK on success, or an error code on failure.
    long cmdSCdcSHostMode(wstring, wstring, wstring, int, long *Status);

    /// @brief Updates the metadata for RSM attributes on the specified scanner.
    /// @param ScannerID     Scanner ID string targeting the desired scanner.
    /// @param AttributeList XML string listing attributes whose metadata should be updated.
    /// @param Async         Non-zero to execute asynchronously; zero for synchronous.
    /// @param Status        Output: status code returned by the CoreScanner API.
    /// @return S_OK on success, or an error code on failure.
    long cmdUpdateAttribMeta(wstring,wstring,int,long *Status);

    /// @brief Flushes any pending Macro PDF barcode sequence on the specified scanner.
    /// @param ScannerID Scanner ID string targeting the desired scanner.
    /// @param Async     Non-zero to execute asynchronously; zero for synchronous.
    /// @param Status    Output: status code returned by the CoreScanner API.
    /// @return S_OK on success, or an error code on failure.
    long cmdFlushMacroPdf(wstring,int,long *Status);

    /// @brief Aborts an active Macro PDF barcode sequence on the specified scanner.
    /// @param ScannerID Scanner ID string targeting the desired scanner.
    /// @param Async     Non-zero to execute asynchronously; zero for synchronous.
    /// @param Status    Output: status code returned by the CoreScanner API.
    /// @return S_OK on success, or an error code on failure.
    long cmdAbortMacroPdf(wstring,int,long *Status);

    /// @brief Sends a software pull-trigger command to the specified scanner.
    /// @param ScannerID Scanner ID string targeting the desired scanner.
    /// @param Async     Non-zero to execute asynchronously; zero for synchronous.
    /// @param Status    Output: status code returned by the CoreScanner API.
    /// @return S_OK on success, or an error code on failure.
    long cmdPullTrigger(wstring,int,long *Status);

    /// @brief Sends a software release-trigger command to the specified scanner.
    /// @param ScannerID Scanner ID string targeting the desired scanner.
    /// @param Async     Non-zero to execute asynchronously; zero for synchronous.
    /// @param Status    Output: status code returned by the CoreScanner API.
    /// @return S_OK on success, or an error code on failure.
    long cmdReleaseTrigger(wstring,int,long *Status);

    /// @brief Commands the scanner to capture a still image.
    /// @param ScannerID Scanner ID string targeting the desired scanner.
    /// @param Async     Non-zero to execute asynchronously; zero for synchronous.
    /// @param Status    Output: status code returned by the CoreScanner API.
    /// @return S_OK on success, or an error code on failure.
    long cmdCaptureImage(wstring,int,long *Status);

    /// @brief Switches the scanner into barcode scanning mode.
    /// @param ScannerID Scanner ID string targeting the desired scanner.
    /// @param Async     Non-zero to execute asynchronously; zero for synchronous.
    /// @param Status    Output: status code returned by the CoreScanner API.
    /// @return S_OK on success, or an error code on failure.
    long cmdSetBarcodeMode(wstring ScannerID, int Async, long *Status);

    /// @brief Commands the scanner to start capturing live video.
    /// @param ScannerID Scanner ID string targeting the desired scanner.
    /// @param Async     Non-zero to execute asynchronously; zero for synchronous.
    /// @param Status    Output: status code returned by the CoreScanner API.
    /// @return S_OK on success, or an error code on failure.
    long cmdCaptureVideo(wstring,int,long *Status);

    /// @brief Aborts an in-progress image or video transfer from the scanner.
    /// @param ScannerID Scanner ID string targeting the desired scanner.
    /// @param Async     Non-zero to execute asynchronously; zero for synchronous.
    /// @param Status    Output: status code returned by the CoreScanner API.
    /// @return S_OK on success, or an error code on failure.
    long cmdAbortImageXfer(wstring,int,long *Status);

    /// @brief Retrieves a Bluetooth pairing barcode image from the specified scanner.
    /// @param ScannerID     Scanner ID string targeting the desired scanner.
    /// @param Async         Non-zero to execute asynchronously; zero for synchronous.
    /// @param Status        Output: status code returned by the CoreScanner API.
    /// @param protocol      Bluetooth protocol identifier.
    /// @param defailtOption Default option code for pairing barcode generation.
    /// @param size          Desired barcode image size code.
    /// @param FilePath      Path where the generated barcode image file should be saved.
    /// @return S_OK on success, or an error code on failure.
    long cmdGetBluetoothPairingBarcode(wstring ScannerID,int Async,long *Status, int protocol, int defailtOption, int size, wstring FilePath);

    /// @brief Enables or disables the keyboard emulator feature on the scanner.
    /// @param bEnable TRUE to enable keyboard emulation; FALSE to disable.
    /// @param Async   Non-zero to execute asynchronously; zero for synchronous.
    /// @param Status  Output: status code returned by the CoreScanner API.
    /// @return S_OK on success, or an error code on failure.
    long cmdEnableKeyboardEmulator(bool bEnable, int Async, long *Status);

    /// @brief Sets the keyboard emulator locale (language layout) on the scanner.
    /// @param Lang   Integer language/locale code for the keyboard emulator.
    /// @param Async  Non-zero to execute asynchronously; zero for synchronous.
    /// @param Status Output: status code returned by the CoreScanner API.
    /// @return S_OK on success, or an error code on failure.
    long cmdSetKeyboardEmulatorLocale(int Lang, int Async, long *Status);

    /// @brief Retrieves the current keyboard emulator configuration from the scanner.
    /// @param bEnable Output: TRUE if keyboard emulation is currently enabled.
    /// @param Lang    Output: currently configured language/locale code.
    /// @param Async   Non-zero to execute asynchronously; zero for synchronous.
    /// @param Status  Output: status code returned by the CoreScanner API.
    /// @return S_OK on success, or an error code on failure.
    long cmdGetKeyboardEmulatorConfig(bool& bEnable, int& Lang, int Async, long *Status);

    /// @brief Sets the Driver ADF (Automatic Document Feeder) source on the scanner.
    /// @param Source XML or string specifying the ADF source configuration.
    /// @param Async  Non-zero to execute asynchronously; zero for synchronous.
    /// @param Status Output: status code returned by the CoreScanner API.
    /// @return S_OK on success, or an error code on failure.
    long cmdSetDADFSource(wstring Source, int Async, long *Status);

    /// @brief Resets the Driver ADF source on the scanner to its default value.
    /// @param Async  Non-zero to execute asynchronously; zero for synchronous.
    /// @param Status Output: status code returned by the CoreScanner API.
    /// @return S_OK on success, or an error code on failure.
    long cmdResetDADFSource(int Async, long *Status);

    /// @brief Reads the current weight from the specified scale scanner.
    /// @param ScannerID Scanner ID string targeting the scale scanner.
    /// @param outXml    Output: BSTR XML string containing the weight reading.
    /// @param Async     Non-zero to execute asynchronously; zero for synchronous.
    /// @param Status    Output: status code returned by the CoreScanner API.
    /// @return S_OK on success, or an error code on failure.
    long cmdReadWeight(wstring,BSTR * outXml,int,long *Status);

    /// @brief Zeros (tares) the specified scale scanner.
    /// @param ScannerID Scanner ID string targeting the scale scanner.
    /// @param Async     Non-zero to execute asynchronously; zero for synchronous.
    /// @param Status    Output: status code returned by the CoreScanner API.
    /// @return S_OK on success, or an error code on failure.
    long cmdZeroScale(wstring,int,long *Status);

    /// @brief Resets the specified scale scanner to its default state.
    /// @param ScannerID Scanner ID string targeting the scale scanner.
    /// @param Async     Non-zero to execute asynchronously; zero for synchronous.
    /// @param Status    Output: status code returned by the CoreScanner API.
    /// @return S_OK on success, or an error code on failure.
    long cmdResetScale(wstring,int,long *Status);

    /// @brief Retrieves the RTA (Real-Time Alert) event status for the specified scanner.
    /// @param ScannerID Scanner ID string targeting the desired scanner.
    /// @param outXml    Output: BSTR XML string with the RTA event status.
    /// @param Status    Output: status code returned by the CoreScanner API.
    /// @return S_OK on success, or an error code on failure.
    long cmdGetRTAEventStatus(wstring, BSTR* outXml, long* Status);

    /// @brief Sets (registers) RTA events with specified limits on the scanner.
    /// @param ScannerID Scanner ID string targeting the desired scanner.
    /// @param outXml    Output: BSTR XML string with the command response.
    /// @param Status    Output: status code returned by the CoreScanner API.
    /// @param events    2D vector of event parameters (event, stat, on-limit, off-limit).
    /// @return S_OK on success, or an error code on failure.
    long cmdSetRTAEventStatus(wstring, BSTR* outXml, long* Status, vector<vector<wstring>> events);

    /// @brief Unregisters previously registered RTA events on the scanner.
    /// @param ScannerID Scanner ID string targeting the desired scanner.
    /// @param outXml    Output: BSTR XML string with the command response.
    /// @param Status    Output: status code returned by the CoreScanner API.
    /// @param events    2D vector of event identifiers to unregister.
    /// @return S_OK on success, or an error code on failure.
    long cmdUnregisterRTAEvent(wstring, BSTR* outXml, long* Status, vector<vector<wstring>> events);

    /// @brief Retrieves the list of RTA events supported by the specified scanner.
    /// @param ScannerID Scanner ID string targeting the desired scanner.
    /// @param outXml    Output: BSTR XML string listing supported RTA events.
    /// @param Status    Output: status code returned by the CoreScanner API.
    /// @return S_OK on success, or an error code on failure.
    long cmdGetSupportedRTAEvents(wstring ScannerID, BSTR* outXml, long* Status);

    /// @brief Suspends or resumes RTA event reporting on the specified scanner.
    /// @param ScannerID Scanner ID string targeting the desired scanner.
    /// @param outXml    Output: BSTR XML string with the command response.
    /// @param Status    Output: status code returned by the CoreScanner API.
    /// @param status    TRUE to suspend RTA reporting; FALSE to resume.
    /// @return S_OK on success, or an error code on failure.
    long cmdSuspendRTAEvent(wstring, BSTR* outXml, long* Status, BOOL status);

    /// @brief Retrieves the current RTA operational state of the specified scanner.
    /// @param ScannerID Scanner ID string targeting the desired scanner.
    /// @param outXml    Output: BSTR XML string describing the RTA state.
    /// @param Status    Output: status code returned by the CoreScanner API.
    /// @return S_OK on success, or an error code on failure.
    long cmdGetRTAState(wstring, BSTR* outXml, long* Status);
    


    /// @brief Returns the singleton CScannerCommands instance.
    /// @return Pointer to the global CScannerCommands object, or nullptr if not initialised.
    static CScannerCommands* GetScannerCommand(){ return m_pThis;}
    
private:
    /// @brief Sends a CoreScanner API command synchronously or asynchronously.
    /// @param opcode  Numeric CoreScanner operation code.
    /// @param inXML   Pointer to a BSTR input XML string (may be NULL).
    /// @param outXML  Pointer to a BSTR that receives the XML response.
    /// @param Async   Non-zero to execute asynchronously; zero for synchronous.
    /// @param status  Output: status code returned by the CoreScanner API.
    /// @return S_OK on success, or a COM/API error code on failure.
    HRESULT Execute(LONG opcode, BSTR* inXML, BSTR* outXML, int Async, LONG* status);

private:

    DWORD m_dwCookie;
    CEventSink * ScannerEventSink;
    ICoreScanner *ScannerInterface;
    LPUNKNOWN ScannerEventSinkUnknown;
    CScannerSDKSampleAppDlg * m_AppDialog;

    static CScannerCommands *m_pThis;

public:
    /// @brief Uploads a custom decode beep tone file to the specified scanner.
    /// @param ScannerID Scanner ID string targeting the desired scanner.
    /// @param FilePath  Full path to the audio (.wav) file to upload as the decode tone.
    /// @param Status    Output: status code returned by the CoreScanner API.
    /// @return S_OK on success, or an error code on failure.
    long cmdUpdateDecodeTone(wstring ScannerID, wstring FilePath, long* Status);

    /// @brief Erases the custom decode beep tone from the specified scanner.
    /// @param ScannerID Scanner ID string targeting the desired scanner.
    /// @param Status    Output: status code returned by the CoreScanner API.
    /// @return S_OK on success, or an error code on failure.
    long cmdEraseDecodeTone(wstring ScannerID, long* Status);

    /// @brief Uploads a custom Electric Fence (Oxpeker) alert tone to the specified scanner.
    /// @param ScannerID Scanner ID string targeting the desired scanner.
    /// @param FilePath  Full path to the audio (.wav) file to upload.
    /// @param Status    Output: status code returned by the CoreScanner API.
    /// @return S_OK on success, or an error code on failure.
    long cmdUploadElectricFenceCustomTone(wstring ScannerID, wstring FilePath, long* Status);

    /// @brief Erases the custom Electric Fence (Oxpeker) alert tone from the specified scanner.
    /// @param ScannerID Scanner ID string targeting the desired scanner.
    /// @param Status    Output: status code returned by the CoreScanner API.
    /// @return S_OK on success, or an error code on failure.
    long cmdEraseElectricFenceCustomTone(wstring ScannerID, long* Status);
};

#define SC (CScannerCommands::GetScannerCommand())
#define CHECK_CMD(x) {if (CScannerCommands::GetScannerCommand() == 0) {AfxMessageBox(L"Command Unavailable", MB_OK|MB_ICONINFORMATION );(return x;}}
#define CHECK_CMD0 {if (CScannerCommands::GetScannerCommand() == 0) {AfxMessageBox(L"Command Unavailable", MB_OK|MB_ICONINFORMATION );return;}}

