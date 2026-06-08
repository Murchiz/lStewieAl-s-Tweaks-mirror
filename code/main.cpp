#include "code/internal/containers.h"
#include "utility.h"
#include "fose/GameTiles.h"
#include "netimmerse.h"
#include "decoding.h"
#include "main.h"
#include "Version.h"
#include "patches.h"
#include "Screenshots.h"
#include "DiaMove.h"
#include "TrueIronsights.h"
#include "LootMenu.h"

extern "C"
{
	BOOL WINAPI DllMain(HMODULE hModule, DWORD dwReason, LPVOID lpreserved)
	{
		if (dwReason == DLL_PROCESS_ATTACH)
		{
			StewieTweakHandle = hModule;
			DisableThreadLibraryCalls(hModule);
		}
		return TRUE;
	}

	bool FOSEPlugin_Query(const FOSEInterface* fose, PluginInfo* info)
	{
		info->infoVersion = PluginInfo::kInfoVersion;
		info->name = "Stewie Tweaks";
		info->version = PLUGIN_VERSION;
		return versionCheck(fose);
	}

	bool FOSEPlugin_Load(const FOSEInterface* fose)
	{
		fose->SetOpcodeBase(0x2132);
		FOSEMessagingInterface* msgIntfc = (FOSEMessagingInterface*)fose->QueryInterface(kInterface_Messaging);
		msgIntfc->RegisterListener(fose->GetPluginHandle(), "FOSE", MessageHandler);

		handleIniOptions();
		writePatches();
		return true;
	}
};

void writePatches()
{
	// add event handlers
	addDeferredInitHandler();
	addPlayerCharacterFunctionHook();
	addSaveLoadHandlers();
	addInitGamesettingsHandler();

	// fix vanilla bugs
	allowKeyboardPauseAndScreenshotWhileControllerConnected();
	patchSaveInventoryScrollPositionWhenClosingPipBoy();
	patchExtraSpaceInDialogue();
	fixInventoryNullSelectionCrash();
	fixNullWorldspaceCrash();
	if (g_bShowMissingMasterNames) patchShowMissingMasterNames();

	if (g_bJumpWhileAiming)	patchJumpWhileAiming();
	if (g_bAimingSpeed) patchAimingSpeed();
	if (g_bAltTabPause) patchAltTabPause();
	if (g_bAutowalk) patchBetterAutoWalk();
	if (g_bXPMessages) patchXP();
	if (g_bKarmaMessages) patchKarmaMessages();
	if (g_bMidairWait) patchMidairWait();
	if (g_bCrippleCritical) patchCrippleCritical();
	if (g_bManualReload) patchManualReload();
	if (g_bNoSkillTags) patchSpeechChecks();
	if (g_bScreenshotPopup) patchScreenshotPopup();
	if (g_bRemoveStatTracking) patchStatTracking();
	if (g_bNoPipboyInCombat) patchPipboyCombat();
	if (g_bFasterSleepWait) patchSleepWait();
	if (g_bPatchHeap) patchHeapSize();
	if (g_bFastTransferHotkeys) patchContainerQtt();
	if (g_bDebugLockpickMenu) patchLockpickDebug();
	if (g_bNoScrollwheelPOVChange) patchChangePOV();
	if (g_bXPShownInCombat) patchCombinedCombatXP();
	if (g_bJumpingCostsAP) patchJumpingAP();
	if (g_bConsoleKeypad) patchConsoleKeypad();
	if (g_bOnlyWaitWhileSitting) patchSitWait();
	if (g_bOverencumberedTweak) patchOverencumbered76();
	if (g_bJumpWhileOverencumbered) patchJumpWhileOverencumbered();
	if (g_bGodmodeNeedsNoAmmo) patchAmmoGodmode();
	if (g_bPatchPipboyLight) patchPipboyLight();
	if (g_bLockpickAllowMouse) patchLockpickMouseCheck();
	if (g_bAllowActivateWhileAnimPlays) patchActivateWhileAnimPlays();
	if (g_bAddDisableCollisionKey) patchAddDisableCollisionKey();
	if (g_bCompassHeightIndicator) patchCompassHeight();
	if (g_bSkipDeathcamHotkey) patchDeathCam();
	if (g_bPatchUnseenCellName) patchInteriorCellPrompt();
	if (g_bRemoveDownloadsButton) patchRemoveDownloadsButton();
	if (g_bEquipBrokenItems) patchEquipBrokenItems();
	if (g_bFasterHackingTransition) patchFasterHackingToComputerTransition();
	if (g_bUseCustomHotkeys) patchCustomHotkeys();
	if (g_bNoPlaceMarkerPopup) patchPlaceMarkerPopup();
	if (g_bSneakBoundsFix) patchSneakBounds();
	if (g_bDeselectQuests || g_bCacheQuestAndNoteMenu) patchDeselectQuests();
	if (g_b24HourClock) patch24HourClock();
	if (g_bTickFix) patchTickFix();
	if (g_bCompassAlphaDisableVanillaAlpha) patchRemoveCompassEdgeFade();
	if (g_bUseWASDAsArrowKeys) patchWASDAsArrowKeys();
	if (g_bShow1To9Hotkeys) patchEscapeKeyInSettingsMenu();
	if (g_bLocalMapColors) patchLocalMapCellIcons();
	if (g_bImprovedAutosave) patchImprovedAutosave();
	if (g_bPatchRepeatJumping) patchHoldingJumpKeepsJumping();
	if (g_bRemoveSneakLabel) patchRemoveSneakLabel();
	if (g_bBetterPickupPrompt) patchPickupPrompt();
	if (g_bNoTCLOutOfBoundsReset) noOutOfBoundsPositionReset();
	if (g_bFixEnhancedCameraGroundSinkBug) refreshPlayerScaleOnPOVChange();
	if (g_bQuickUse) patchQuickUse();
	if (g_bInstantContinueButton) patchContinueButtonNoConfirm();
	if (g_iLevelsPerPerk > 1) patchLevelUpMenuPerkPerLevel();
	if (g_bNumberedDialogHotkeys) patchDialogNumberHotkeys();
	if (g_bNoAutoContinueDialog) patchNoAutoContinueDialog();
	if (g_bBetterFlycam) replaceFlycamMovementChecks();
	if (g_bFasterTitleMenu)	patchFaterTitleMenu();
	if (g_bCustomControllerDeadzones) disableControllerDeadzones();
	if (g_bUKKeyboard) patchUKKeyboard();
	if (g_bKeepContainerItemDisplayedOnMouseover) keepContainerItemTileWhenLosingHover();
	if (g_bDisableGetHitIMOD) patchDisableGetHitShader();
	if (g_bAdjustableScopeZoom) patchZoomingScope();
	if (g_bDisableWeaponFOV) patchDisableWeaponFOVZoom();
	if (g_bDisableInteriorFog) patchDisableInteriorFog();
	if (g_bWeightlessItems) patchWeightlessItems();
	if (g_bKeepSelectedConsoleRef) AddConsoleOpenCloseHooks();
	if (g_bHideEnemyMarkers) patchHideEnemyMarkers();
	if (g_bKeepXPBarWhenClosingMenus) patchKeepXPBarWhenClosingMenus();
	if (g_bAddRGBSliders) patchAddRGBSlidersToSettingsMenu();
	if (g_bShowCurrencyInContainers) patchShowCapsInContainers();
	if (g_bHackTerminalsWithoutSkill) patchAllowHackingWithoutSkill();
	if (g_bPickLocksWithoutSkill) patchAllowLockpickWithoutSkill();
	if (g_bSleepInOwnedBeds) patchSleepInOwnedBeds();
	if (g_bJumpingDoesntDropGrabbedItem) patchDontDropItemWhenJumping();
	if (g_bShowWeaponAmmoUseInMenus) patchShowWeaponAmmoUseInMenus();
	if (g_bQuestTextVisibleWhileAiming) patchKeepQuestTextVisibleWhenAiming();
	if (g_bNoInteriorBlackLoadingScreen) patchInstantInteriorTransition();
	if (g_bFireWhileLanding) patchAllowFiringWhileLanding();
	if (g_bListMissingModsOnLoad) patchPrintMissingModsInWarningPopup();
	if (g_bDecreasedDialogueClickDelay) decreaseDialogueClickingDelay();
	if (g_bDescriptiveMarkerAddedMessage) patchCmdShowMapMessage();
	if (g_bDisableLoadingScreenTips) patchDisableLoadingTips();
	if (g_bDisableTutorialMessages) patchDisableTutorialMessages();
	if (g_bHackingImproved) patchImproveHacking();
	if (g_bAudioDistortion) setShouldDistortAudio();
	if (g_bUltrawideSupport) patchMinigameAndScopesUltrawideSupport();
	if (g_bDontMirrorTexturesInRAM)	patchTextureMemoryAllocator();
	if (g_bCacheQuestAndNoteMenu) patchLazyInitMapMenu();
	if (g_bNoteMenuShowSeparateMenu) patchUseBookMenuForNotes();
	if (g_bCustomScreenshotFormat) Screenshots::InitHooks();
	if (g_bDontShowContainerAfterLockpick) patchLockpickContainer();
	if (g_bNoSkillBooksAbove100) patchNoUseBookIfSkillLevel100();
	if (g_bOnlyChangeCameraHeightIfPOVKeyHeld) patchScrollingDoesntZoomIfPOVIsntHeld();
	if (g_bSortNotesTab) patchSortNotes();
	if (g_bSortQuestsTab) patchSortQuests();
	if (g_bCompareWeaponStats) patchInventoryCompareWeaponDamage();
	if (g_bCompareArmorStats) patchInventoryCompareArmorStats();
	if (g_bHUDShowRegionNames) patchHUDRegionLocationNameDisplay();
	if (g_bCookableGrenades) patchCookableGrenades();
	if (g_bUseFirstPersonEmptyClipSound) patchLouderThirdPersonEmptyClipSound();
	if (g_bLevelUpScrollWheelSupport) patchLevelUpMenuScrollwheel();
	if (g_bKeepHolotapePlayingWhenSelectingOtherNotes) patchContinueHolotapeWhenViewingOtherNotes();
	if (g_bHideUnknownNPCNames || g_bUnspokenNPCIndicator) hideNPCNamesIfNotSpokenTo();
	if (g_bHideInvisibleUndiscoveredLocations) patchUnDiscoveredLocationVisibilityHUD();
	if (g_bIgnoreCompanionsVATS) patchIgnoreCompanionsVATS();
	if (g_bNoLTRTOnPipboy) removeLTRTOnPipboyWhenControllerIsConnected();
	if (g_bSightingNodeSupport)	SmoothIronsightCamera::InitHooks();
	if (g_bQueueSemiAutoShots) patchFixSemiAutoFireQueueing();
	if (g_bLocationalMeleeDamage) patchLocationalMeleeDamage();
	if (g_bNoPlayerNameLimit) patchNoCharacterNameLimit();
	if (g_bLockpickRememberBobbyPinAngle) patchLockpickRememberBobbyPinAngle();

	if (g_bImprovedAutosave && g_iAutosaveTimeMS) PCFunctionCallbacks.push_back(&AutosaveTimerCallback);
	if (g_iReloadCurrentSaveKey) PCFunctionCallbacks.push_back(&ReloadSaveCallback);
	if (g_iCreateSaveKey) PCFunctionCallbacks.push_back(&CreateFullSaveCallback);
	if (g_iIncrementalSaveKey) PCFunctionCallbacks.push_back(&CreateIncrementalSaveCallback);
	if (g_bVatsExitKey)
	{
		patchVATSExitKey();
		PCFunctionCallbacks.push_back(&ExitVATSCallback);
	}

	if (g_bManualReloadPreventAutoFiringAnim || g_bOvercookedGrenadesExplode) PCFunctionCallbacks.push_back(&ResetPreventFireCallback);
}

void DeferredInit()
{
	g_thePlayer = PlayerCharacter::GetSingleton();
	if (g_bConsoleBackground) patchConsoleBackground();
	if (g_bDisableTutorialMessages)
	{
		DisableScript((Script*)LookupFormByID(FormID::kCGTutorialSCRIPT));
	}

	PrintAndClearQueuedConsoleMessages();
}

bool versionCheck(const FOSEInterface* fose)
{
	if (fose->isEditor) return false;
	if (fose->foseVersion < PACKED_FOSE_VERSION)
	{
		_ERROR("FOSE version too old (got %08X expected at least %08X)", fose->foseVersion, PACKED_FOSE_VERSION);
		MessageBoxA(nullptr, "lStewieAl's Tweaks requires at least FOSE version v1.3b2.", "Stewie Tweaks", 0);
		return false;
	}
	if (fose->runtimeVersion != FALLOUT_VERSION)
	{
		_ERROR("Incorrect runtime version (got %08X need %08X)", fose->runtimeVersion, FALLOUT_VERSION);
		return false;
	}
	return true;
}