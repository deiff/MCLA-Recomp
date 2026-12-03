#include <cstdio>
#include <cstdint>
#include "../ppc/ppc_config.h"
#include "../ppc/ppc_context.h"
#include "../ppc/ppc_recomp_shared.h"

struct KernelImportEntry { const char* name; PPCFunc* host; };

PPC_FUNC(__imp__XamShowSigninUI) {
    static bool logged = false;
    printf("[STUB] __imp__XamShowSigninUI\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__XamShowFriendsUI) {
    static bool logged = false;
    printf("[STUB] __imp__XamShowFriendsUI\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__XamShowGamerCardUIForXUID) {
    static bool logged = false;
    printf("[STUB] __imp__XamShowGamerCardUIForXUID\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__XamShowAchievementsUI) {
    static bool logged = false;
    printf("[STUB] __imp__XamShowAchievementsUI\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__XamShowPlayerReviewUI) {
    static bool logged = false;
    printf("[STUB] __imp__XamShowPlayerReviewUI\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__XamShowMarketplaceUI) {
    static bool logged = false;
    printf("[STUB] __imp__XamShowMarketplaceUI\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__XamShowDeviceSelectorUI) {
    static bool logged = false;
    printf("[STUB] __imp__XamShowDeviceSelectorUI\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__XamShowDirtyDiscErrorUI) {
    static bool logged = false;
    printf("[STUB] __imp__XamShowDirtyDiscErrorUI\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__XamShowMessageBoxUIEx) {
    static bool logged = false;
    printf("[STUB] __imp__XamShowMessageBoxUIEx\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__XamLoaderTerminateTitle) {
    static bool logged = false;
    printf("[STUB] __imp__XamLoaderTerminateTitle\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__XamLoaderLaunchTitle) {
    static bool logged = false;
    printf("[STUB] __imp__XamLoaderLaunchTitle\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__DbgPrint) {
    static bool logged = false;
    printf("[STUB] __imp__DbgPrint\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp____C_specific_handler) {
    static bool logged = false;
    printf("[STUB] __imp____C_specific_handler\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__MmQueryAddressProtect) {
    static bool logged = false;
    printf("[STUB] __imp__MmQueryAddressProtect\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__RtlImageXexHeaderField) {
    static bool logged = false;
    printf("[STUB] __imp__RtlImageXexHeaderField\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__HalReturnToFirmware) {
    static bool logged = false;
    printf("[STUB] __imp__HalReturnToFirmware\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__RtlFillMemoryUlong) {
    static bool logged = false;
    printf("[STUB] __imp__RtlFillMemoryUlong\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__KeBugCheckEx) {
    static bool logged = false;
    printf("[STUB] __imp__KeBugCheckEx\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__RtlCompareMemoryUlong) {
    static bool logged = false;
    printf("[STUB] __imp__RtlCompareMemoryUlong\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__NtQueryVirtualMemory) {
    static bool logged = false;
    printf("[STUB] __imp__NtQueryVirtualMemory\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__RtlRaiseException) {
    static bool logged = false;
    printf("[STUB] __imp__RtlRaiseException\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__XamLoaderSetLaunchData) {
    static bool logged = false;
    printf("[STUB] __imp__XamLoaderSetLaunchData\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__XamLoaderGetLaunchData) {
    static bool logged = false;
    printf("[STUB] __imp__XamLoaderGetLaunchData\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__XamCreateEnumeratorHandle) {
    static bool logged = false;
    printf("[STUB] __imp__XamCreateEnumeratorHandle\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__XMsgStartIORequestEx) {
    static bool logged = false;
    printf("[STUB] __imp__XMsgStartIORequestEx\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__XMsgStartIORequest) {
    static bool logged = false;
    printf("[STUB] __imp__XMsgStartIORequest\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__XMsgInProcessCall) {
    static bool logged = false;
    printf("[STUB] __imp__XMsgInProcessCall\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__XamGetPrivateEnumStructureFromHandle) {
    static bool logged = false;
    printf("[STUB] __imp__XamGetPrivateEnumStructureFromHandle\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__NetDll_getsockname) {
    static bool logged = false;
    printf("[STUB] __imp__NetDll_getsockname\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__NetDll_connect) {
    static bool logged = false;
    printf("[STUB] __imp__NetDll_connect\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__NetDll_listen) {
    static bool logged = false;
    printf("[STUB] __imp__NetDll_listen\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__NetDll_accept) {
    static bool logged = false;
    printf("[STUB] __imp__NetDll_accept\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__NetDll_select) {
    static bool logged = false;
    printf("[STUB] __imp__NetDll_select\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__NetDll_recv) {
    static bool logged = false;
    printf("[STUB] __imp__NetDll_recv\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__NetDll_recvfrom) {
    static bool logged = false;
    printf("[STUB] __imp__NetDll_recvfrom\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__NetDll_send) {
    static bool logged = false;
    printf("[STUB] __imp__NetDll_send\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__NetDll_sendto) {
    static bool logged = false;
    printf("[STUB] __imp__NetDll_sendto\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__NetDll_inet_addr) {
    static bool logged = false;
    printf("[STUB] __imp__NetDll_inet_addr\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__NetDll___WSAFDIsSet) {
    static bool logged = false;
    printf("[STUB] __imp__NetDll___WSAFDIsSet\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__NetDll_XNetCleanup) {
    static bool logged = false;
    printf("[STUB] __imp__NetDll_XNetCleanup\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__NetDll_XNetRegisterKey) {
    static bool logged = false;
    printf("[STUB] __imp__NetDll_XNetRegisterKey\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__NetDll_XNetUnregisterKey) {
    static bool logged = false;
    printf("[STUB] __imp__NetDll_XNetUnregisterKey\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__NetDll_XNetXnAddrToInAddr) {
    static bool logged = false;
    printf("[STUB] __imp__NetDll_XNetXnAddrToInAddr\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__NetDll_XNetServerToInAddr) {
    static bool logged = false;
    printf("[STUB] __imp__NetDll_XNetServerToInAddr\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__NetDll_XNetUnregisterInAddr) {
    static bool logged = false;
    printf("[STUB] __imp__NetDll_XNetUnregisterInAddr\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__NetDll_XNetConnect) {
    static bool logged = false;
    printf("[STUB] __imp__NetDll_XNetConnect\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__NetDll_XNetGetConnectStatus) {
    static bool logged = false;
    printf("[STUB] __imp__NetDll_XNetGetConnectStatus\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__NetDll_XNetQosListen) {
    static bool logged = false;
    printf("[STUB] __imp__NetDll_XNetQosListen\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__NetDll_XNetQosLookup) {
    static bool logged = false;
    printf("[STUB] __imp__NetDll_XNetQosLookup\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__NetDll_XNetQosRelease) {
    static bool logged = false;
    printf("[STUB] __imp__NetDll_XNetQosRelease\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__XNetLogonGetTitleID) {
    static bool logged = false;
    printf("[STUB] __imp__XNetLogonGetTitleID\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__XamUserReadProfileSettings) {
    static bool logged = false;
    printf("[STUB] __imp__XamUserReadProfileSettings\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__XamUserGetXUID) {
    static bool logged = false;
    printf("[STUB] __imp__XamUserGetXUID\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__XamFree) {
    static bool logged = false;
    printf("[STUB] __imp__XamFree\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__XamAlloc) {
    static bool logged = false;
    printf("[STUB] __imp__XamAlloc\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__XamTaskShouldExit) {
    static bool logged = false;
    printf("[STUB] __imp__XamTaskShouldExit\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__XamTaskCloseHandle) {
    static bool logged = false;
    printf("[STUB] __imp__XamTaskCloseHandle\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__XamTaskSchedule) {
    static bool logged = false;
    printf("[STUB] __imp__XamTaskSchedule\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__XamContentCreateEx) {
    static bool logged = false;
    printf("[STUB] __imp__XamContentCreateEx\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__XamContentClose) {
    static bool logged = false;
    printf("[STUB] __imp__XamContentClose\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__XamContentCreateEnumerator) {
    static bool logged = false;
    printf("[STUB] __imp__XamContentCreateEnumerator\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__XamContentGetDeviceState) {
    static bool logged = false;
    printf("[STUB] __imp__XamContentGetDeviceState\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__XamContentGetDeviceData) {
    static bool logged = false;
    printf("[STUB] __imp__XamContentGetDeviceData\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__XamEnumerate) {
    static bool logged = false;
    printf("[STUB] __imp__XamEnumerate\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__XamUserGetName) {
    static bool logged = false;
    printf("[STUB] __imp__XamUserGetName\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__XamUserAreUsersFriends) {
    static bool logged = false;
    printf("[STUB] __imp__XamUserAreUsersFriends\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__XamUserCheckPrivilege) {
    static bool logged = false;
    printf("[STUB] __imp__XamUserCheckPrivilege\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__XamUserCreateStatsEnumerator) {
    static bool logged = false;
    printf("[STUB] __imp__XamUserCreateStatsEnumerator\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__XamReadTileToTexture) {
    static bool logged = false;
    printf("[STUB] __imp__XamReadTileToTexture\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__XamParseGamerTileKey) {
    static bool logged = false;
    printf("[STUB] __imp__XamParseGamerTileKey\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__XamWriteGamerTile) {
    static bool logged = false;
    printf("[STUB] __imp__XamWriteGamerTile\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__XamUserCreateAchievementEnumerator) {
    static bool logged = false;
    printf("[STUB] __imp__XamUserCreateAchievementEnumerator\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__XamGetExecutionId) {
    static bool logged = false;
    printf("[STUB] __imp__XamGetExecutionId\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__XAudioGetSpeakerConfig) {
    static bool logged = false;
    printf("[STUB] __imp__XAudioGetSpeakerConfig\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__KeBugCheck) {
    static bool logged = false;
    printf("[STUB] __imp__KeBugCheck\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__KeAcquireSpinLockAtRaisedIrql) {
    static bool logged = false;
    printf("[STUB] __imp__KeAcquireSpinLockAtRaisedIrql\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__KeRaiseIrqlToDpcLevel) {
    static bool logged = false;
    printf("[STUB] __imp__KeRaiseIrqlToDpcLevel\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__KfLowerIrql) {
    static bool logged = false;
    printf("[STUB] __imp__KfLowerIrql\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__KeTryToAcquireSpinLockAtRaisedIrql) {
    static bool logged = false;
    printf("[STUB] __imp__KeTryToAcquireSpinLockAtRaisedIrql\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__KeReleaseSpinLockFromRaisedIrql) {
    static bool logged = false;
    printf("[STUB] __imp__KeReleaseSpinLockFromRaisedIrql\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__XAudioGetVoiceCategoryVolume) {
    static bool logged = false;
    printf("[STUB] __imp__XAudioGetVoiceCategoryVolume\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__XAudioGetVoiceCategoryVolumeChangeMask) {
    static bool logged = false;
    printf("[STUB] __imp__XAudioGetVoiceCategoryVolumeChangeMask\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__KeWaitForMultipleObjects) {
    static bool logged = false;
    printf("[STUB] __imp__KeWaitForMultipleObjects\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__XMAReleaseContext) {
    static bool logged = false;
    printf("[STUB] __imp__XMAReleaseContext\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__XMACreateContext) {
    static bool logged = false;
    printf("[STUB] __imp__XMACreateContext\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__ExFreePool) {
    static bool logged = false;
    printf("[STUB] __imp__ExFreePool\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__XAudioRegisterRenderDriverClient) {
    static bool logged = false;
    printf("[STUB] __imp__XAudioRegisterRenderDriverClient\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__XAudioUnregisterRenderDriverClient) {
    static bool logged = false;
    printf("[STUB] __imp__XAudioUnregisterRenderDriverClient\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__XAudioSubmitRenderDriverFrame) {
    static bool logged = false;
    printf("[STUB] __imp__XAudioSubmitRenderDriverFrame\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__KfReleaseSpinLock) {
    static bool logged = false;
    printf("[STUB] __imp__KfReleaseSpinLock\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__KfAcquireSpinLock) {
    static bool logged = false;
    printf("[STUB] __imp__KfAcquireSpinLock\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__sprintf) {
    static bool logged = false;
    printf("[STUB] __imp__sprintf\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__VdEnableDisableClockGating) {
    static bool logged = false;
    printf("[STUB] __imp__VdEnableDisableClockGating\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp___vsnprintf) {
    static bool logged = false;
    printf("[STUB] __imp___vsnprintf\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__VdShutdownEngines) {
    static bool logged = false;
    printf("[STUB] __imp__VdShutdownEngines\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__VdIsHSIOTrainingSucceeded) {
    static bool logged = false;
    printf("[STUB] __imp__VdIsHSIOTrainingSucceeded\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__VdInitializeScalerCommandBuffer) {
    static bool logged = false;
    printf("[STUB] __imp__VdInitializeScalerCommandBuffer\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__KeLeaveCriticalRegion) {
    static bool logged = false;
    printf("[STUB] __imp__KeLeaveCriticalRegion\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__VdRetrainEDRAM) {
    static bool logged = false;
    printf("[STUB] __imp__VdRetrainEDRAM\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__VdRetrainEDRAMWorker) {
    static bool logged = false;
    printf("[STUB] __imp__VdRetrainEDRAMWorker\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__KeEnterCriticalRegion) {
    static bool logged = false;
    printf("[STUB] __imp__KeEnterCriticalRegion\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__KeLockL2) {
    static bool logged = false;
    printf("[STUB] __imp__KeLockL2\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__KeUnlockL2) {
    static bool logged = false;
    printf("[STUB] __imp__KeUnlockL2\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__StfsControlDevice) {
    static bool logged = false;
    printf("[STUB] __imp__StfsControlDevice\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__StfsCreateDevice) {
    static bool logged = false;
    printf("[STUB] __imp__StfsCreateDevice\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__NtQueryVolumeInformationFile) {
    static bool logged = false;
    printf("[STUB] __imp__NtQueryVolumeInformationFile\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__XeKeysConsoleSignatureVerification) {
    static bool logged = false;
    printf("[STUB] __imp__XeKeysConsoleSignatureVerification\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__XeCryptSha) {
    static bool logged = false;
    printf("[STUB] __imp__XeCryptSha\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__NtWriteFile) {
    static bool logged = false;
    printf("[STUB] __imp__NtWriteFile\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__XeKeysConsolePrivateKeySign) {
    static bool logged = false;
    printf("[STUB] __imp__XeKeysConsolePrivateKeySign\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp___snprintf) {
    static bool logged = false;
    printf("[STUB] __imp___snprintf\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__NtFlushBuffersFile) {
    static bool logged = false;
    printf("[STUB] __imp__NtFlushBuffersFile\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__IoDismountVolume) {
    static bool logged = false;
    printf("[STUB] __imp__IoDismountVolume\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__RtlTimeToTimeFields) {
    static bool logged = false;
    printf("[STUB] __imp__RtlTimeToTimeFields\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__ExTerminateThread) {
    static bool logged = false;
    printf("[STUB] __imp__ExTerminateThread\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__RtlCompareStringN) {
    static bool logged = false;
    printf("[STUB] __imp__RtlCompareStringN\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__NtDeviceIoControlFile) {
    static bool logged = false;
    printf("[STUB] __imp__NtDeviceIoControlFile\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__XexLoadImageHeaders) {
    static bool logged = false;
    printf("[STUB] __imp__XexLoadImageHeaders\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__RtlMultiByteToUnicodeN) {
    static bool logged = false;
    printf("[STUB] __imp__RtlMultiByteToUnicodeN\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__RtlUnicodeToMultiByteN) {
    static bool logged = false;
    printf("[STUB] __imp__RtlUnicodeToMultiByteN\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__IoInvalidDeviceRequest) {
    static bool logged = false;
    printf("[STUB] __imp__IoInvalidDeviceRequest\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__ObReferenceObject) {
    static bool logged = false;
    printf("[STUB] __imp__ObReferenceObject\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__IoCreateDevice) {
    static bool logged = false;
    printf("[STUB] __imp__IoCreateDevice\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__IoDeleteDevice) {
    static bool logged = false;
    printf("[STUB] __imp__IoDeleteDevice\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__ExAllocatePoolTypeWithTag) {
    static bool logged = false;
    printf("[STUB] __imp__ExAllocatePoolTypeWithTag\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__RtlTimeFieldsToTime) {
    static bool logged = false;
    printf("[STUB] __imp__RtlTimeFieldsToTime\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__IoCompleteRequest) {
    static bool logged = false;
    printf("[STUB] __imp__IoCompleteRequest\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__DbgBreakPoint) {
    static bool logged = false;
    printf("[STUB] __imp__DbgBreakPoint\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__RtlUpcaseUnicodeChar) {
    static bool logged = false;
    printf("[STUB] __imp__RtlUpcaseUnicodeChar\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__ObIsTitleObject) {
    static bool logged = false;
    printf("[STUB] __imp__ObIsTitleObject\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__IoCheckShareAccess) {
    static bool logged = false;
    printf("[STUB] __imp__IoCheckShareAccess\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__IoSetShareAccess) {
    static bool logged = false;
    printf("[STUB] __imp__IoSetShareAccess\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__IoRemoveShareAccess) {
    static bool logged = false;
    printf("[STUB] __imp__IoRemoveShareAccess\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__IoDismountVolumeByFileHandle) {
    static bool logged = false;
    printf("[STUB] __imp__IoDismountVolumeByFileHandle\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__NtQueryDirectoryFile) {
    static bool logged = false;
    printf("[STUB] __imp__NtQueryDirectoryFile\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__NtReadFileScatter) {
    static bool logged = false;
    printf("[STUB] __imp__NtReadFileScatter\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__NtDuplicateObject) {
    static bool logged = false;
    printf("[STUB] __imp__NtDuplicateObject\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__XexUnloadImage) {
    static bool logged = false;
    printf("[STUB] __imp__XexUnloadImage\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__XexLoadImage) {
    static bool logged = false;
    printf("[STUB] __imp__XexLoadImage\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__XamSessionRefObjByHandle) {
    static bool logged = false;
    printf("[STUB] __imp__XamSessionRefObjByHandle\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__XamSessionCreateHandle) {
    static bool logged = false;
    printf("[STUB] __imp__XamSessionCreateHandle\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__XamVoiceHeadsetPresent) {
    static bool logged = false;
    printf("[STUB] __imp__XamVoiceHeadsetPresent\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__XamVoiceClose) {
    static bool logged = false;
    printf("[STUB] __imp__XamVoiceClose\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__XMsgCancelIORequest) {
    static bool logged = false;
    printf("[STUB] __imp__XMsgCancelIORequest\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__XamVoiceSubmitPacket) {
    static bool logged = false;
    printf("[STUB] __imp__XamVoiceSubmitPacket\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__XamVoiceCreate) {
    static bool logged = false;
    printf("[STUB] __imp__XamVoiceCreate\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__XamInputGetCapabilities) {
    static bool logged = false;
    printf("[STUB] __imp__XamInputGetCapabilities\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__XamInputGetState) {
    static bool logged = false;
    printf("[STUB] __imp__XamInputGetState\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__XamInputSetState) {
    static bool logged = false;
    printf("[STUB] __imp__XamInputSetState\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__XamInputGetKeystrokeEx) {
    static bool logged = false;
    printf("[STUB] __imp__XamInputGetKeystrokeEx\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__RtlUnwind) {
    static bool logged = false;
    printf("[STUB] __imp__RtlUnwind\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__NtCancelTimer) {
    static bool logged = false;
    printf("[STUB] __imp__NtCancelTimer\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__NtSetTimerEx) {
    static bool logged = false;
    printf("[STUB] __imp__NtSetTimerEx\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__NtCreateTimer) {
    static bool logged = false;
    printf("[STUB] __imp__NtCreateTimer\n"); fflush(stdout);
    ctx.r3.u64 = 0;
}

KernelImportEntry KernelImports[] = {
    { "__imp__XGetVideoMode", __imp__XGetVideoMode },
    { "__imp__XamShowSigninUI", __imp__XamShowSigninUI },
    { "__imp__XamShowFriendsUI", __imp__XamShowFriendsUI },
    { "__imp__XamShowGamerCardUIForXUID", __imp__XamShowGamerCardUIForXUID },
    { "__imp__XamShowAchievementsUI", __imp__XamShowAchievementsUI },
    { "__imp__XamShowPlayerReviewUI", __imp__XamShowPlayerReviewUI },
    { "__imp__XamShowMarketplaceUI", __imp__XamShowMarketplaceUI },
    { "__imp__XamShowDeviceSelectorUI", __imp__XamShowDeviceSelectorUI },
    { "__imp__XamShowDirtyDiscErrorUI", __imp__XamShowDirtyDiscErrorUI },
    { "__imp__XamShowMessageBoxUIEx", __imp__XamShowMessageBoxUIEx },
    { "__imp__XGetLanguage", __imp__XGetLanguage },
    { "__imp__XGetAVPack", __imp__XGetAVPack },
    { "__imp__XamLoaderTerminateTitle", __imp__XamLoaderTerminateTitle },
    { "__imp__XamLoaderLaunchTitle", __imp__XamLoaderLaunchTitle },
    { "__imp__ObDereferenceObject", __imp__ObDereferenceObject },
    { "__imp__KeSetBasePriorityThread", __imp__KeSetBasePriorityThread },
    { "__imp__ObReferenceObjectByHandle", __imp__ObReferenceObjectByHandle },
    { "__imp__KeSetDisableBoostThread", __imp__KeSetDisableBoostThread },
    { "__imp__KeSetAffinityThread", __imp__KeSetAffinityThread },
    { "__imp__NtClose", __imp__NtClose },
    { "__imp__NtCreateEvent", __imp__NtCreateEvent },
    { "__imp__ExGetXConfigSetting", __imp__ExGetXConfigSetting },
    { "__imp__XexCheckExecutablePrivilege", __imp__XexCheckExecutablePrivilege },
    { "__imp__DbgPrint", __imp__DbgPrint },
    { "__imp____C_specific_handler", __imp____C_specific_handler },
    { "__imp__MmAllocatePhysicalMemoryEx", __imp__MmAllocatePhysicalMemoryEx },
    { "__imp__MmQueryAllocationSize", __imp__MmQueryAllocationSize },
    { "__imp__MmFreePhysicalMemory", __imp__MmFreePhysicalMemory },
    { "__imp__MmQueryAddressProtect", __imp__MmQueryAddressProtect },
    { "__imp__RtlLeaveCriticalSection", __imp__RtlLeaveCriticalSection },
    { "__imp__RtlEnterCriticalSection", __imp__RtlEnterCriticalSection },
    { "__imp__RtlImageXexHeaderField", __imp__RtlImageXexHeaderField },
    { "__imp__HalReturnToFirmware", __imp__HalReturnToFirmware },
    { "__imp__NtAllocateVirtualMemory", __imp__NtAllocateVirtualMemory },
    { "__imp__RtlFillMemoryUlong", __imp__RtlFillMemoryUlong },
    { "__imp__KeBugCheckEx", __imp__KeBugCheckEx },
    { "__imp__KeGetCurrentProcessType", __imp__KeGetCurrentProcessType },
    { "__imp__NtFreeVirtualMemory", __imp__NtFreeVirtualMemory },
    { "__imp__RtlCompareMemoryUlong", __imp__RtlCompareMemoryUlong },
    { "__imp__RtlInitializeCriticalSection", __imp__RtlInitializeCriticalSection },
    { "__imp__NtQueryVirtualMemory", __imp__NtQueryVirtualMemory },
    { "__imp__RtlRaiseException", __imp__RtlRaiseException },
    { "__imp__RtlNtStatusToDosError", __imp__RtlNtStatusToDosError },
    { "__imp__NtWaitForSingleObjectEx", __imp__NtWaitForSingleObjectEx },
    { "__imp__XamLoaderSetLaunchData", __imp__XamLoaderSetLaunchData },
    { "__imp__XNotifyGetNext", __imp__XNotifyGetNext },
    { "__imp__XamLoaderGetLaunchData", __imp__XamLoaderGetLaunchData },
    { "__imp__XamLoaderGetLaunchDataSize", __imp__XamLoaderGetLaunchDataSize },
    { "__imp__XGetGameRegion", __imp__XGetGameRegion },
    { "__imp__XamCreateEnumeratorHandle", __imp__XamCreateEnumeratorHandle },
    { "__imp__XMsgStartIORequestEx", __imp__XMsgStartIORequestEx },
    { "__imp__XMsgStartIORequest", __imp__XMsgStartIORequest },
    { "__imp__XamGetSystemVersion", __imp__XamGetSystemVersion },
    { "__imp__XMsgInProcessCall", __imp__XMsgInProcessCall },
    { "__imp__XamGetPrivateEnumStructureFromHandle", __imp__XamGetPrivateEnumStructureFromHandle },
    { "__imp__NetDll_WSAStartup", __imp__NetDll_WSAStartup },
    { "__imp__NetDll_WSACleanup", __imp__NetDll_WSACleanup },
    { "__imp__NetDll_socket", __imp__NetDll_socket },
    { "__imp__NetDll_closesocket", __imp__NetDll_closesocket },
    { "__imp__NetDll_ioctlsocket", __imp__NetDll_ioctlsocket },
    { "__imp__NetDll_setsockopt", __imp__NetDll_setsockopt },
    { "__imp__NetDll_getsockname", __imp__NetDll_getsockname },
    { "__imp__NetDll_bind", __imp__NetDll_bind },
    { "__imp__NetDll_connect", __imp__NetDll_connect },
    { "__imp__NetDll_listen", __imp__NetDll_listen },
    { "__imp__NetDll_accept", __imp__NetDll_accept },
    { "__imp__NetDll_select", __imp__NetDll_select },
    { "__imp__NetDll_recv", __imp__NetDll_recv },
    { "__imp__NetDll_recvfrom", __imp__NetDll_recvfrom },
    { "__imp__NetDll_send", __imp__NetDll_send },
    { "__imp__NetDll_sendto", __imp__NetDll_sendto },
    { "__imp__NetDll_inet_addr", __imp__NetDll_inet_addr },
    { "__imp__NetDll_WSAGetLastError", __imp__NetDll_WSAGetLastError },
    { "__imp__NetDll___WSAFDIsSet", __imp__NetDll___WSAFDIsSet },
    { "__imp__NetDll_XNetStartup", __imp__NetDll_XNetStartup },
    { "__imp__NetDll_XNetCleanup", __imp__NetDll_XNetCleanup },
    { "__imp__NetDll_XNetRegisterKey", __imp__NetDll_XNetRegisterKey },
    { "__imp__NetDll_XNetUnregisterKey", __imp__NetDll_XNetUnregisterKey },
    { "__imp__NetDll_XNetXnAddrToInAddr", __imp__NetDll_XNetXnAddrToInAddr },
    { "__imp__NetDll_XNetServerToInAddr", __imp__NetDll_XNetServerToInAddr },
    { "__imp__NetDll_XNetUnregisterInAddr", __imp__NetDll_XNetUnregisterInAddr },
    { "__imp__NetDll_XNetConnect", __imp__NetDll_XNetConnect },
    { "__imp__NetDll_XNetGetConnectStatus", __imp__NetDll_XNetGetConnectStatus },
    { "__imp__NetDll_XNetQosListen", __imp__NetDll_XNetQosListen },
    { "__imp__NetDll_XNetQosLookup", __imp__NetDll_XNetQosLookup },
    { "__imp__NetDll_XNetQosRelease", __imp__NetDll_XNetQosRelease },
    { "__imp__NetDll_XNetGetTitleXnAddr", __imp__NetDll_XNetGetTitleXnAddr },
    { "__imp__NetDll_XNetGetEthernetLinkStatus", __imp__NetDll_XNetGetEthernetLinkStatus },
    { "__imp__XNetLogonGetTitleID", __imp__XNetLogonGetTitleID },
    { "__imp__XamUserGetSigninState", __imp__XamUserGetSigninState },
    { "__imp__XamUserReadProfileSettings", __imp__XamUserReadProfileSettings },
    { "__imp__XamUserGetXUID", __imp__XamUserGetXUID },
    { "__imp__XamFree", __imp__XamFree },
    { "__imp__XamAlloc", __imp__XamAlloc },
    { "__imp__XamTaskShouldExit", __imp__XamTaskShouldExit },
    { "__imp__XamTaskCloseHandle", __imp__XamTaskCloseHandle },
    { "__imp__XamTaskSchedule", __imp__XamTaskSchedule },
    { "__imp__XamContentCreateEx", __imp__XamContentCreateEx },
    { "__imp__XamContentClose", __imp__XamContentClose },
    { "__imp__XamContentCreateEnumerator", __imp__XamContentCreateEnumerator },
    { "__imp__XamContentGetDeviceState", __imp__XamContentGetDeviceState },
    { "__imp__XamContentGetDeviceData", __imp__XamContentGetDeviceData },
    { "__imp__XamEnumerate", __imp__XamEnumerate },
    { "__imp__XamNotifyCreateListener", __imp__XamNotifyCreateListener },
    { "__imp__XamUserGetName", __imp__XamUserGetName },
    { "__imp__XamUserAreUsersFriends", __imp__XamUserAreUsersFriends },
    { "__imp__XamUserCheckPrivilege", __imp__XamUserCheckPrivilege },
    { "__imp__XamUserCreateStatsEnumerator", __imp__XamUserCreateStatsEnumerator },
    { "__imp__XamReadTileToTexture", __imp__XamReadTileToTexture },
    { "__imp__XamParseGamerTileKey", __imp__XamParseGamerTileKey },
    { "__imp__XamWriteGamerTile", __imp__XamWriteGamerTile },
    { "__imp__XamUserCreateAchievementEnumerator", __imp__XamUserCreateAchievementEnumerator },
    { "__imp__XamGetExecutionId", __imp__XamGetExecutionId },
    { "__imp__XAudioGetSpeakerConfig", __imp__XAudioGetSpeakerConfig },
    { "__imp__RtlTryEnterCriticalSection", __imp__RtlTryEnterCriticalSection },
    { "__imp__KeBugCheck", __imp__KeBugCheck },
    { "__imp__KeTlsAlloc", __imp__KeTlsAlloc },
    { "__imp__KeTlsGetValue", __imp__KeTlsGetValue },
    { "__imp__KeTlsSetValue", __imp__KeTlsSetValue },
    { "__imp__KeTlsFree", __imp__KeTlsFree },
    { "__imp__KeAcquireSpinLockAtRaisedIrql", __imp__KeAcquireSpinLockAtRaisedIrql },
    { "__imp__KeRaiseIrqlToDpcLevel", __imp__KeRaiseIrqlToDpcLevel },
    { "__imp__KfLowerIrql", __imp__KfLowerIrql },
    { "__imp__KeTryToAcquireSpinLockAtRaisedIrql", __imp__KeTryToAcquireSpinLockAtRaisedIrql },
    { "__imp__KeReleaseSpinLockFromRaisedIrql", __imp__KeReleaseSpinLockFromRaisedIrql },
    { "__imp__ExRegisterTitleTerminateNotification", __imp__ExRegisterTitleTerminateNotification },
    { "__imp__KeSetEvent", __imp__KeSetEvent },
    { "__imp__KeReleaseSemaphore", __imp__KeReleaseSemaphore },
    { "__imp__XAudioGetVoiceCategoryVolume", __imp__XAudioGetVoiceCategoryVolume },
    { "__imp__XAudioGetVoiceCategoryVolumeChangeMask", __imp__XAudioGetVoiceCategoryVolumeChangeMask },
    { "__imp__KeWaitForSingleObject", __imp__KeWaitForSingleObject },
    { "__imp__KeWaitForMultipleObjects", __imp__KeWaitForMultipleObjects },
    { "__imp__KeResumeThread", __imp__KeResumeThread },
    { "__imp__ExCreateThread", __imp__ExCreateThread },
    { "__imp__KeInitializeSemaphore", __imp__KeInitializeSemaphore },
    { "__imp__MmGetPhysicalAddress", __imp__MmGetPhysicalAddress },
    { "__imp__XMAReleaseContext", __imp__XMAReleaseContext },
    { "__imp__XMACreateContext", __imp__XMACreateContext },
    { "__imp__KeQueryPerformanceFrequency", __imp__KeQueryPerformanceFrequency },
    { "__imp__ExFreePool", __imp__ExFreePool },
    { "__imp__XAudioRegisterRenderDriverClient", __imp__XAudioRegisterRenderDriverClient },
    { "__imp__XAudioUnregisterRenderDriverClient", __imp__XAudioUnregisterRenderDriverClient },
    { "__imp__XAudioSubmitRenderDriverFrame", __imp__XAudioSubmitRenderDriverFrame },
    { "__imp__KfReleaseSpinLock", __imp__KfReleaseSpinLock },
    { "__imp__KfAcquireSpinLock", __imp__KfAcquireSpinLock },
    { "__imp__KiApcNormalRoutineNop", __imp__KiApcNormalRoutineNop },
    { "__imp__VdEnableRingBufferRPtrWriteBack", __imp__VdEnableRingBufferRPtrWriteBack },
    { "__imp__VdInitializeRingBuffer", __imp__VdInitializeRingBuffer },
    { "__imp__VdSetSystemCommandBufferGpuIdentifierAddress", __imp__VdSetSystemCommandBufferGpuIdentifierAddress },
    { "__imp__VdPersistDisplay", __imp__VdPersistDisplay },
    { "__imp__VdSwap", __imp__VdSwap },
    { "__imp__VdGetSystemCommandBuffer", __imp__VdGetSystemCommandBuffer },
    { "__imp__sprintf", __imp__sprintf },
    { "__imp__VdEnableDisableClockGating", __imp__VdEnableDisableClockGating },
    { "__imp___vsnprintf", __imp___vsnprintf },
    { "__imp__VdShutdownEngines", __imp__VdShutdownEngines },
    { "__imp__VdQueryVideoMode", __imp__VdQueryVideoMode },
    { "__imp__VdGetCurrentDisplayInformation", __imp__VdGetCurrentDisplayInformation },
    { "__imp__VdSetDisplayMode", __imp__VdSetDisplayMode },
    { "__imp__VdSetGraphicsInterruptCallback", __imp__VdSetGraphicsInterruptCallback },
    { "__imp__VdInitializeEngines", __imp__VdInitializeEngines },
    { "__imp__VdIsHSIOTrainingSucceeded", __imp__VdIsHSIOTrainingSucceeded },
    { "__imp__VdGetCurrentDisplayGamma", __imp__VdGetCurrentDisplayGamma },
    { "__imp__VdQueryVideoFlags", __imp__VdQueryVideoFlags },
    { "__imp__VdCallGraphicsNotificationRoutines", __imp__VdCallGraphicsNotificationRoutines },
    { "__imp__VdInitializeScalerCommandBuffer", __imp__VdInitializeScalerCommandBuffer },
    { "__imp__KeLeaveCriticalRegion", __imp__KeLeaveCriticalRegion },
    { "__imp__VdRetrainEDRAM", __imp__VdRetrainEDRAM },
    { "__imp__VdRetrainEDRAMWorker", __imp__VdRetrainEDRAMWorker },
    { "__imp__KeEnterCriticalRegion", __imp__KeEnterCriticalRegion },
    { "__imp__ObDeleteSymbolicLink", __imp__ObDeleteSymbolicLink },
    { "__imp__ObCreateSymbolicLink", __imp__ObCreateSymbolicLink },
    { "__imp__RtlInitAnsiString", __imp__RtlInitAnsiString },
    { "__imp__KeLockL2", __imp__KeLockL2 },
    { "__imp__KeUnlockL2", __imp__KeUnlockL2 },
    { "__imp__KeResetEvent", __imp__KeResetEvent },
    { "__imp__XexGetProcedureAddress", __imp__XexGetProcedureAddress },
    { "__imp__XexGetModuleHandle", __imp__XexGetModuleHandle },
    { "__imp__StfsControlDevice", __imp__StfsControlDevice },
    { "__imp__StfsCreateDevice", __imp__StfsCreateDevice },
    { "__imp__NtQueryVolumeInformationFile", __imp__NtQueryVolumeInformationFile },
    { "__imp__NtOpenFile", __imp__NtOpenFile },
    { "__imp__XeKeysConsoleSignatureVerification", __imp__XeKeysConsoleSignatureVerification },
    { "__imp__XeCryptSha", __imp__XeCryptSha },
    { "__imp__NtWriteFile", __imp__NtWriteFile },
    { "__imp__NtReadFile", __imp__NtReadFile },
    { "__imp__XeKeysConsolePrivateKeySign", __imp__XeKeysConsolePrivateKeySign },
    { "__imp__NtCreateFile", __imp__NtCreateFile },
    { "__imp___snprintf", __imp___snprintf },
    { "__imp__NtFlushBuffersFile", __imp__NtFlushBuffersFile },
    { "__imp__IoDismountVolume", __imp__IoDismountVolume },
    { "__imp__NtCreateSemaphore", __imp__NtCreateSemaphore },
    { "__imp__NtReleaseSemaphore", __imp__NtReleaseSemaphore },
    { "__imp__NtWaitForMultipleObjectsEx", __imp__NtWaitForMultipleObjectsEx },
    { "__imp__NtSetEvent", __imp__NtSetEvent },
    { "__imp__NtSetInformationFile", __imp__NtSetInformationFile },
    { "__imp__NtQueryFullAttributesFile", __imp__NtQueryFullAttributesFile },
    { "__imp__NtQueryInformationFile", __imp__NtQueryInformationFile },
    { "__imp__RtlTimeToTimeFields", __imp__RtlTimeToTimeFields },
    { "__imp__NtCreateMutant", __imp__NtCreateMutant },
    { "__imp__NtReleaseMutant", __imp__NtReleaseMutant },
    { "__imp__NtResumeThread", __imp__NtResumeThread },
    { "__imp__ExTerminateThread", __imp__ExTerminateThread },
    { "__imp__RtlCompareStringN", __imp__RtlCompareStringN },
    { "__imp__NtDeviceIoControlFile", __imp__NtDeviceIoControlFile },
    { "__imp__XexLoadImageHeaders", __imp__XexLoadImageHeaders },
    { "__imp__KeQuerySystemTime", __imp__KeQuerySystemTime },
    { "__imp__RtlMultiByteToUnicodeN", __imp__RtlMultiByteToUnicodeN },
    { "__imp__NtClearEvent", __imp__NtClearEvent },
    { "__imp__RtlUnicodeToMultiByteN", __imp__RtlUnicodeToMultiByteN },
    { "__imp__IoInvalidDeviceRequest", __imp__IoInvalidDeviceRequest },
    { "__imp__ObReferenceObject", __imp__ObReferenceObject },
    { "__imp__IoCreateDevice", __imp__IoCreateDevice },
    { "__imp__IoDeleteDevice", __imp__IoDeleteDevice },
    { "__imp__ExAllocatePoolTypeWithTag", __imp__ExAllocatePoolTypeWithTag },
    { "__imp__RtlTimeFieldsToTime", __imp__RtlTimeFieldsToTime },
    { "__imp__IoCompleteRequest", __imp__IoCompleteRequest },
    { "__imp__DbgBreakPoint", __imp__DbgBreakPoint },
    { "__imp__RtlUpcaseUnicodeChar", __imp__RtlUpcaseUnicodeChar },
    { "__imp__ObIsTitleObject", __imp__ObIsTitleObject },
    { "__imp__IoCheckShareAccess", __imp__IoCheckShareAccess },
    { "__imp__IoSetShareAccess", __imp__IoSetShareAccess },
    { "__imp__IoRemoveShareAccess", __imp__IoRemoveShareAccess },
    { "__imp__IoDismountVolumeByFileHandle", __imp__IoDismountVolumeByFileHandle },
    { "__imp__NtQueryDirectoryFile", __imp__NtQueryDirectoryFile },
    { "__imp__NtReadFileScatter", __imp__NtReadFileScatter },
    { "__imp__NtDuplicateObject", __imp__NtDuplicateObject },
    { "__imp__KeDelayExecutionThread", __imp__KeDelayExecutionThread },
    { "__imp__XexUnloadImage", __imp__XexUnloadImage },
    { "__imp__XexLoadImage", __imp__XexLoadImage },
    { "__imp__XamSessionRefObjByHandle", __imp__XamSessionRefObjByHandle },
    { "__imp__XamSessionCreateHandle", __imp__XamSessionCreateHandle },
    { "__imp__XamVoiceHeadsetPresent", __imp__XamVoiceHeadsetPresent },
    { "__imp__XamVoiceClose", __imp__XamVoiceClose },
    { "__imp__XMsgCancelIORequest", __imp__XMsgCancelIORequest },
    { "__imp__XamVoiceSubmitPacket", __imp__XamVoiceSubmitPacket },
    { "__imp__XamVoiceCreate", __imp__XamVoiceCreate },
    { "__imp__XamInputGetCapabilities", __imp__XamInputGetCapabilities },
    { "__imp__XamInputGetState", __imp__XamInputGetState },
    { "__imp__XamInputSetState", __imp__XamInputSetState },
    { "__imp__XamInputGetKeystrokeEx", __imp__XamInputGetKeystrokeEx },
    { "__imp__XamUserGetSigninInfo", __imp__XamUserGetSigninInfo },
    { "__imp__RtlUnwind", __imp__RtlUnwind },
    { "__imp__NtCancelTimer", __imp__NtCancelTimer },
    { "__imp__NtSetTimerEx", __imp__NtSetTimerEx },
    { "__imp__NtCreateTimer", __imp__NtCreateTimer },
    { nullptr, nullptr }
};
