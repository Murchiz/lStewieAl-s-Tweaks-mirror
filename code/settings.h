#pragma once
#include <SimpleINILibrary\SimpleIni.h>
#define INI_NAME "stewie_tweaks.ini"
#define MO2_VFS_DLL_NAME "usvfs_x86.dll"

int g_bScreenshotPopup = 0;
int g_bPrintToConsole = 1;

int g_bKarmaMessages = 0;
int g_bPatchGood = 0;
int g_bPatchEvil = 0;

int g_bCrippleCritical = 0;
int g_bPatchCritical = 1;
int g_bPatchCripple = 1;

int g_bAimingSpeed = 0;
int g_bPatchAimingMelee = 1;
int g_bPatchAimingNonMelee = 1;

int g_bNoScrollwheelPOVChange = 0;
int g_bDisableFirstToThird = 1;
int g_bDisableThirdToFirst = 1;

int g_bFasterSleepWait = 0;
double g_fWaitTime = 0.3;

int g_bNoPipboyInCombat = 0;
int g_bPipBoyCombatShowMessage = 1;
int g_bPipboyUseActionPoints = 0;
int g_iPipboyAPCost = 50;

int g_bJumpingCostsAP = 0;
int g_iJumpAPCost = 20;
int g_bJumpWithoutEnoughAP = 1;

int g_bXPShownInCombat = 0;
int g_iCombatXPDelay = 3000;

int g_bNoSkillTags = 0;
int g_bRemoveTag = 1;

int g_bAltTabPause = 0;
int g_bJumpWhileAiming = 0;
int g_bMidairWait = 0;

int g_bXPMessages = 0;
int g_bAutowalk = 0;
int g_bDebugLockpickMenu = 0;

int g_bManualReload = 0;

int g_bOnlyWaitWhileSitting = 0;
int g_bRemoveStatTracking = 0;

int g_bPatchHeap = 0;
int g_iHeapSizeInMB = 400;

int g_bAddDisableCollisionKey = 0;
int g_iDisableCollisionKey = 49 * 7 + 4; // 'N' key

int g_bCompassHeightIndicator = 0;
int g_iCompassHeight = 200;

int g_bOverencumberedTweak = 0;
int g_iEncumberedAPDrain = 1;
int g_iEncumberedAPDrainMS = 100;
int g_iEncumberedJumpAPCost = 5;
int g_bEncumberedJumpWithoutEnoughAP = 1;
int g_bRemoveEncumbranceMessage = 0;

int g_bUseCustomHotkeys = 0;
int g_iConsoleKey = 41;

int g_bPatchUnseenCellName = 0;
int g_bPatchRespawnedCellName = 0;
int g_bUnnameUnvisitedCells = 0;

int g_bScreenshotCopyToClipboard = 1;
char g_iScreenshotExtension = 'j';
int g_iScreenshotJpgQuality = 100;
char g_iScreenshotTiffCompression = 'N';
int g_iScreenshotTiffColorDepth = 8;

int g_iNoteSortingMode = 0;
int g_iQuestSortingMode = 0;

int g_bRegionNamesUpdateNearMapMarkers = 0;

int g_bNoteMenuRequireShiftHeld = 0;

int g_bConsoleKeypad = 0;
int g_bFastTransferHotkeys = 0;
int g_bJumpWhileOverencumbered = 0;
int g_bGodmodeNeedsNoAmmo = 0;
int g_bPatchPipboyLight = 0;
int g_bLockpickAllowMouse = 0;
int g_bAllowActivateWhileAnimPlays = 0;
int g_bSkipDeathcamHotkey = 0;
int g_bRemoveDownloadsButton = 0;
int g_bEquipBrokenItems = 0;
int g_bFasterHackingTransition = 0;
int g_bNoPlaceMarkerPopup = 0;
int g_bDeselectQuests = 0;
int g_bSneakBoundsFix = 0;
int g_b24HourClock = 0;
int g_bCompassAlphaDisableVanillaAlpha = 0;
int g_bUseWASDAsArrowKeys = 0;
int g_bShow1To9Hotkeys = 0;
int g_bLocalMapColors = 0;
int g_bPatchRepeatJumping = 0;
int g_bRemoveSneakLabel = 0;
int g_bBetterPickupPrompt = 0;
int g_bNoTCLOutOfBoundsReset = 0;
int g_bFixEnhancedCameraGroundSinkBug = 0;
int g_bQuickUse = 0;
int g_bInstantContinueButton = 0;
int g_iLevelsPerPerk = 1;
int g_bVatsExitKey = 0;
int g_bNumberedDialogHotkeys = 0;
int g_bNoAutoContinueDialog = 0;
int g_bBetterFlycam = 0;
int g_bFasterTitleMenu = 0;
int g_bUKKeyboard = 0;
int g_bCustomControllerDeadzones = 0;
int g_iControllerDeadzone = 0;
double g_ufControllerDeadzone = 0;
float g_fControllerDeadzone = 0;
int g_bKeepContainerItemDisplayedOnMouseover = 0;
int g_bDisableGetHitIMOD = 0;
int g_bDisableHitShaderOnlyInGodmode = 0;
int g_bAdjustableScopeZoom = 0;
int g_bDisableWeaponFOV = 0;
int g_bDisableInteriorFog = 0;
int g_bKeepSelectedConsoleRef = 0;
int g_bConsoleBackground = 0;
int g_bHideEnemyMarkers = 0;
int g_bKeepXPBarWhenClosingMenus = 0;
int g_bAddRGBSliders = 0;
int g_bShowCurrencyInContainers = 0;
int g_bHackTerminalsWithoutSkill = 0;
int g_bPickLocksWithoutSkill = 0;
int g_bSleepInOwnedBeds = 0;
int g_bJumpingDoesntDropGrabbedItem = 0;
int g_bShowWeaponAmmoUseInMenus = 0;
int g_bQuestTextVisibleWhileAiming = 0;
int g_bNoInteriorBlackLoadingScreen = 0;
int g_bFireWhileLanding = 0;
int g_bListMissingModsOnLoad = 0;
int g_bDecreasedDialogueClickDelay = 0;
int g_bDescriptiveMarkerAddedMessage = 0;
int g_bDisableLoadingScreenTips = 0;
int g_bDisableTutorialMessages = 0;
int g_bHackingImproved = 0;
int g_bAudioDistortion = 0;
int g_bUltrawideSupport = 0;
int g_bDontMirrorTexturesInRAM = 0;
int g_bCacheQuestAndNoteMenu = 0;
int g_bNoteMenuShowSeparateMenu = 0;
int g_bCustomScreenshotFormat = 0;
int g_bDontShowContainerAfterLockpick = 0;
int g_bSortNotesTab = 0;
int g_bSortQuestsTab = 0;
int g_bNoSkillBooksAbove100 = 0;
int g_bOnlyChangeCameraHeightIfPOVKeyHeld = 0;
int g_bCompareWeaponStats = 0;
int g_bCompareArmorStats = 0;
int g_bHUDShowRegionNames = 0;
int g_bWeightlessItems = 0;
int g_bCookableGrenades = 0;
int g_bUseFirstPersonEmptyClipSound = 0;
int g_bLevelUpScrollWheelSupport = 0;
int g_bKeepHolotapePlayingWhenSelectingOtherNotes = 0;
int g_bUnspokenNPCIndicator = 0;
int g_bHideUnknownNPCNames = 0;
int g_bHideInvisibleUndiscoveredLocations = 0;
int g_bPauseOnSaveLoad = 0;
int g_bIgnoreCompanionsVATS = 0;
int g_bNoLTRTOnPipboy = 0;
int g_bSightingNodeSupport = 0;
int g_bQueueSemiAutoShots = 0;
int g_bLocationalMeleeDamage = 0;
int g_bNoPlayerNameLimit = 0;
int g_bLockpickRememberBobbyPinAngle;

float g_fSmootherIronsightsLerpRate = 0.15;
int g_iIronsightsCameraEasingFunction = 1;
int g_bIronsightsKeepCrosshair = 0;

int g_bShowNameOnDeadNPCs = 0;

int g_iManualReloadClipSizeThreshold = 0;
int g_bManualReloadPreventAutoFiringAnim = 1;
int g_bManualReloadPlayNoAmmoSound = 1;

int g_bWeightlessArmor = 1;
int g_bWeightlessAid = 1;
int g_bWeightlessWeapons = 1;
int g_bWeightlessMisc = 1;

int g_bDeepFryAudio = 0;
int g_bInteriorTransitionFadeIn = 1;
double g_fUltrawideMenuFOVScale = 0.9972;

int g_bHackingNoSingleCharacterAttempts = 0;
int g_bHackingRemoveDudIfAllowanceFull = 0;
int g_bHackingNoSpecialInputPrinting = 0;
int g_bHackingNoAllowRepeatWords = 0;

int g_bTickFix = 0;
int g_bGetTickCountFix = 1;
int g_bFastExit = 1;
int g_bFastResolution = 0;
int g_bRemoveRCSafeGaurd = 1;

int g_bImprovedAutosave = 0;
int g_iReloadCurrentSaveKey = 68;
int g_iCreateSaveKey = 0;
int g_iIncrementalSaveKey = 0;
int g_iAutosaveTimeMS = 2 * 60 * 1000;
int g_iMinAutosaveIntervalMS = 0;
int g_iAutoSaveIndex = 0;
int g_iMaxAutosaveCount = 5;
int g_bPeriodicFullsave = 0;
int g_iIncrementalSaveIndex = 0;
int g_iMaxIncrementalSaveCount = 5;
int g_bAllowBackwardsAutowalk = 0;

int g_bNoSpaceClosesContainer = 1;
int g_bInventorySelectionAlwaysVisible = 1;
int g_bQuickUseBooks = 1;

const float g_fHealthBufferPercentage = 0.75;
const float g_fHealthBufferScale = 0.67;//g_fHealthBufferPercentage ? ((1- g_fHealthBufferPercentage) / g_fHealthBufferPercentage) : 0;

int g_bZoomableNonScopedWeapons = 0;
float g_fScopeZoomRate = 0.025;
float g_fShiftZoomModifier = 2.0;
float g_fMaxScopeZoomMult = 0;
float g_fMinScopeZoomMult = 0;

UInt32 g_iScopeResetTimeMS = 0;
int g_bSmoothScrollZoom = 0;
int g_bZoomBinocularsOnly = 0;
int g_bResetZoomOnWeaponChange = 1;
float g_fMinScopeFOV = 7.5F;
float g_fMaxScopeFOV = 75.0F;

int g_bDisableGrenadeDistanceIncrease = 1;
int g_bOvercookedGrenadesExplode = 1;
int g_bCookableGrenadesPlaySound = 1;
int g_bGrenadeTimerCountdown = 0;
char* g_sCookableGrenadesPlaySoundName = nullptr;
char* g_sCookableGrenadesPlaySoundNameAlt = nullptr;
float g_fMinGrenadeTimer = 0.0F;

int g_bDescriptiveNVACLog = 1;
int g_bShowRecompiledAllScriptsWarning = 1;
int g_bShowMissingMasterNames = 1;

extern HMODULE StewieTweakHandle;
int GetOrCreateHotkey(CSimpleIniA* ini, char* name, char* comment);

void handleIniOptions()
{
	char iniPath[MAX_PATH];
	GetModuleFileNameA(StewieTweakHandle, iniPath, MAX_PATH);
	strcpy_s((char*)(strrchr(iniPath, '\\') + 1), MAX_PATH, INI_NAME);

	CSimpleIniA ini;
	ini.SetUnicode();
	auto errVal = ini.LoadFile(iniPath);
	if (errVal == SI_Error::SI_FILE)
	{
		if (GetModuleHandle(MO2_VFS_DLL_NAME))
		{
			// user is using VFS and will probably not notice the ini if it were to generate in the MO2 overwrites folder, so don't create one
			MessageBoxA(NULL, "Tweaks INI not found, please download it or create an empty file stewie_tweaks.ini in \'Data\\FOSE\\Plugins\\\' !", "Stewie Tweaks", MB_ICONINFORMATION);
			return;
		}
	}

	ini.SetSortAlphabetically(ini.GetOrCreate("INI", "bSortAlphabetically", 0, "; sort the ini alphabetically"));
	ini.SetPrependNewKeys(ini.GetOrCreate("INI", "bPrependNewSettings", 1, "; add new settings to the top of the ini"));
	g_bDescriptiveNVACLog = ini.GetLongValue("INI", "bDescriptiveNVACLog", 1);// , "; add the module address to NVAC logs");
	g_bShowRecompiledAllScriptsWarning = ini.GetLongValue("INI", "bShowRecompiledAllScriptsWarning", 1);// , "; show a warning if a loaded mod has recompiled all scripts");
	g_bShowMissingMasterNames = ini.GetLongValue("INI", "bShowMissingMasterNames", 1);// , "; show the names of missing masters when loading");

	g_bScreenshotPopup = ini.GetOrCreate("Tweaks", "bNoScreenshotPopup", 0, "; stop the \"Screenshot Created\" message, optionally printing the message to console instead");
	g_bKarmaMessages = ini.GetOrCreate("Tweaks", "bNoKarmaMessages", 0, "; modify when good/bad karma messages and sounds occur");
	g_bCrippleCritical = ini.GetOrCreate("Tweaks", "bNoCrippleCriticalMessages", 0, "; stop the messages when crippling/critical hitting an enemy");
	g_bAimingSpeed = ini.GetOrCreate("Tweaks", "bAimingSpeed", 0, "; remove the movement penalty while aiming");
	g_bNoScrollwheelPOVChange = ini.GetOrCreate("Tweaks", "bNoScrollwheelPOVChange", 0, "; stop scrollwheel changing point of view from 1st->3rd or vice versa");
	g_bFasterSleepWait = ini.GetOrCreate("Tweaks", "bFasterSleepWait", 0, "; increase the hour countdown speed while waiting or sleeping");
	g_bNoPipboyInCombat = ini.GetOrCreate("Tweaks", "bNoPipBoyInCombat", 0, "; disallow use of the Pip-Boy during combat");
	g_bJumpingCostsAP = ini.GetOrCreate("Tweaks", "bJumpingCostsAP", 0, "; make jumping cost action points");
	g_bXPShownInCombat = ini.GetOrCreate("Tweaks", "bNoXPBarInCombat", 0, "; delay XP popups till the end of combat");
	g_bNoSkillTags = ini.GetOrCreate("Tweaks", "bNoSkillTags", 0, "; remove the skill requirement prefix from dialog topics");
	g_bOverencumberedTweak = ini.GetOrCreate("Tweaks", "bOverencumberedTweak", 0, "; enable running and jumping for Action Points while over-encumbered");
	g_bJumpWhileOverencumbered = ini.GetOrCreate("Tweaks", "bJumpWhileOverencumbered", 0, "; allow jumping while over-encumbered");
	g_bPatchHeap = ini.GetOrCreate("Tweaks", "bPatchHeapSize", 0, "; increase the initial heap size (helps performance in containers)");
	g_bAddDisableCollisionKey = ini.GetOrCreate("Tweaks", "bAddDisableCollisionKey", 0, "; add a hotkey to disable collision");
	g_bCompassHeightIndicator = ini.GetOrCreate("Tweaks", "bCompassHeightIndicator", 0, "; use custom icons to show whether an NPC is above or below the player");
	g_bUseCustomHotkeys = ini.GetOrCreate("Tweaks", "bUseCustomHotkeys", 0, "; add custom hotkeys for console etc.");
	g_bPatchUnseenCellName = ini.GetOrCreate("Tweaks", "bPatchUnseenCellName", 0, "; add an asterisk to the entrance prompt of unvisited interiors, and a plus for respawned interiors");
	g_bUseWASDAsArrowKeys = ini.GetOrCreate("Tweaks", "bUseWASDAsArrowKeys", 0, "; allow use of WASD keys as arrows in menus, and E and space to accept");
	g_bTickFix = ini.GetOrCreate("Tweaks", "bTickFix", 0, "; fixes the 59hz microstutter bug");
	g_bConsoleKeypad = ini.GetOrCreate("Tweaks", "bConsoleKeypad", 0, "; add support for the numpad buttons /*-+., enter and 0-9 to be used in console");
	g_bFastTransferHotkeys = ini.GetOrCreate("Tweaks", "bFastTransferHotkeys", 0, "; add hotkeys ctrl and shift to transfer a single item or a stack of items when clicking in inventories");
	g_bAltTabPause = ini.GetOrCreate("Tweaks", "bNoAltTabPause", 0, "; prevent opening the pause menu when switching the game via Alt-Tab");
	g_bJumpWhileAiming = ini.GetOrCreate("Tweaks", "bJumpWhileAiming", 0, "; remove the block on jumping while aiming");
	g_bMidairWait = ini.GetOrCreate("Tweaks", "bMidairWait", 0, "; allow waiting in midair");
	g_bXPMessages = ini.GetOrCreate("Tweaks", "bNoXPMessages", 0, "; disable all XP messages");
	g_bAutowalk = ini.GetOrCreate("Tweaks", "bBetterAutoWalk", 0, "; moving left or right no longer cancels auto-walk");
	g_bDebugLockpickMenu = ini.GetOrCreate("Tweaks", "bDebugLockpickMenu", 0, "; show cheat info at the lockpick menu");
	g_bManualReload = ini.GetOrCreate("Tweaks", "bManualReload", 0, "; stop the player's automatic reloading when the clip is emptied");
	g_bOnlyWaitWhileSitting = ini.GetOrCreate("Tweaks", "bOnlyAllowWaitWhileSitting", 0, "; only allow waiting while sitting");
	g_bRemoveStatTracking = ini.GetOrCreate("Tweaks", "bRemoveStatTracking", 0, "; prevents the tracking of misc stats");
	g_bJumpWhileOverencumbered = ini.GetOrCreate("Tweaks", "bJumpWhileOverencumbered", 0, "; allow jumping while over-encumbered");
	g_bGodmodeNeedsNoAmmo = ini.GetOrCreate("Tweaks", "bGodmodeNeedsNoAmmo", 0, "; allow the player to fire with 0 bullets in god-mode");
	g_bPatchPipboyLight = ini.GetOrCreate("Tweaks", "bKeepPipboyLightOnCellChange", 0, "; retain the Pip-Boy light status when entering an exterior cell");
	g_bLockpickAllowMouse = ini.GetOrCreate("Tweaks", "bLockpickAllowMouse", 0, "; allow the use of left clicking to rotate during lock-pick");
	g_bAllowActivateWhileAnimPlays = ini.GetOrCreate("Tweaks", "bAllowActivateWhileAnimPlays", 0, "; allows activating while performing another action, e.g. start reloading, open a door and finish reloading on the other side");
	g_bSkipDeathcamHotkey = ini.GetOrCreate("Tweaks", "bSkipDeathcamHotkey", 0, "; Adds a hot-key 'Left-Alt' to instantly end the player death-cam");
	g_bRemoveDownloadsButton = ini.GetOrCreate("Tweaks", "bRemoveDownloadsButton", 0, "; remove the useless downloads button from the main menu");
	g_bEquipBrokenItems = ini.GetOrCreate("Tweaks", "bEquipBrokenItems", 0, "; allow equipping of broken items");
	g_bFasterHackingTransition = ini.GetOrCreate("Tweaks", "bFasterHackingTransition", 0, "; decrease the delay after a successful hack by 2.5 seconds");
	g_bNoPlaceMarkerPopup = ini.GetOrCreate("Tweaks", "bNoPlaceMarkerPopup", 0, "; don't show the Place/Remove marker when placing markers on the map");
	g_bDeselectQuests = ini.GetOrCreate("Tweaks", "bDeselectQuests", 0, "; allow deselecting of the active quest in the PipBoy quests tab");
	g_b24HourClock = ini.GetOrCreate("Tweaks", "b24HourClock", 0, "; changes the sleep / wait clock to be in 24 hour format");
	g_bCompassAlphaDisableVanillaAlpha = ini.GetOrCreate("Tweaks", "bDisableCompassEdgeAlpha", 0, "; disable the alpha effect given to markers on the right edge of compass");
	g_bShow1To9Hotkeys = ini.GetOrCreate("Tweaks", "bShow1To9Hotkeys", 0, "; add hotkeys 1-9 to the settings menu");
	g_bLocalMapColors = ini.GetOrCreate("Tweaks", "bInteriorRespawnIndicator", 0, "; show respawned cells as red, and visited cells as white on the local map");
	g_bPatchRepeatJumping = ini.GetOrCreate("Tweaks", "bPatchRepeatJumping", 0, "; holding the jump button repeatedly jumps");
	g_bRemoveSneakLabel = ini.GetOrCreate("Tweaks", "bRemoveSneakLabel", 0, "; remove the [HIDDEN] etc. label from the HUD");
	g_bBetterPickupPrompt = ini.GetOrCreate("Tweaks", "bBetterPickupPrompt", 0, "; show the value and weight for a whole stack of items while looting and indicate the weight in red if it would overencumber you");
	g_bNoTCLOutOfBoundsReset = ini.GetOrCreate("Tweaks", "bNoTCLOutOfBoundsReset", 0, "; don't reset player position when out of bounds if TCL is active");
	g_bFixEnhancedCameraGroundSinkBug = ini.GetOrCreate("Tweaks", "bFixEnhancedCameraGroundSinkBug", 0, "; fixes a bug in the Enhanced Camera mod where the player would sink into the ground when changing from first to third person");
	g_bQuickUse = ini.GetOrCreate("Tweaks", "bQuickUse", 0, "; Add hotkeys to instantly equip the crosshair and container selections");
	g_bInstantContinueButton = ini.GetOrCreate("Tweaks", "bInstantContinueButton", 0, "; skip the \"Continue from your last saved game?\" prompt when clicking continue game");
	g_iLevelsPerPerk = ini.GetOrCreate("Tweaks", "iLevelsPerPerk", 1, "; acts like the iLevelsPerPerk gamesetting from New Vegas, only earning a perk every X levels");
	g_bVatsExitKey = ini.GetOrCreate("Tweaks", "bVatsExitKey", 0, "; adds hotkeys Left-Alt or Right Mouse to instantly end the VATS killcam");
	g_bNumberedDialogHotkeys = ini.GetOrCreate("Tweaks", "bNumberedDialogHotkeys", 0, "; adds hotkeys 0-9 to select options in the dialog menu (recommended use with VUI+'s numbered topics setting)");
	g_bNoAutoContinueDialog = ini.GetOrCreate("Tweaks", "bNoAutoContinueDialog", 0, "; stops dialog with NPCs being skipped automatically");
	g_bBetterFlycam = ini.GetOrCreate("Tweaks", "bBetterFlycam", 0, "; add hotkeys to rotate the flycam camera, and increase the run speed");
	g_bUKKeyboard = ini.GetOrCreate("Tweaks", "bUKKeyboard", 0, "; use the UK keyboard layout");
	g_bFasterTitleMenu = ini.GetOrCreate("Tweaks", "bFasterTitleMenu", 0, "; remove the wait for the Fallout 3 logo to be at full alpha");
	g_bCustomControllerDeadzones = ini.GetOrCreate("Tweaks", "bCustomControllerDeadzones", 0, "; set the controller thumbstick deadzones under [Controller Deadzone]");
	g_bKeepContainerItemDisplayedOnMouseover = ini.GetOrCreate("Tweaks", "bKeepContainerItemDisplayedOnMouseover", 0, "; keep the container item description displayed when mousing over it");
	g_bDisableGetHitIMOD = ini.GetOrCreate("Tweaks", "bDisableHitShader", 0, "; disables the radial blur when damaged (optionally only when in god-mode)");
	g_bSneakBoundsFix = ini.GetOrCreate("Tweaks", "bSneakBoundsFix", 0, "; make the player and companions collision box shorter when sneaking");
	g_bAdjustableScopeZoom = ini.GetOrCreate("Tweaks", "bAdjustableScopeZoom", 0, "; allows scrollwheel to zoom while using a scope");
	g_bDisableWeaponFOV = ini.GetOrCreate("Tweaks", "bDisableWeaponFOV", 0, "; disables zooming when aiming with non-scoped weapons");
	g_bDisableInteriorFog = ini.GetOrCreate("Tweaks", "bDisableInteriorFog", 0, "; removes fog from interiors");
	g_bKeepSelectedConsoleRef = ini.GetOrCreate("Tweaks", "bKeepSelectedConsoleRef", 0, "; remembers the selected ref when closing the console (provided it is still loaded)");
	g_bConsoleBackground = ini.GetOrCreate("Tweaks", "bConsoleBackground", 0, "; adds a background to the console");
	g_bHideEnemyMarkers = ini.GetOrCreate("Tweaks", "bHideEnemyMarkers", 0, "; hide the enemy markers from the compass");
	g_bKeepXPBarWhenClosingMenus = ini.GetOrCreate("Tweaks", "bKeepXPBarWhenClosingMenus", 0, "; don't hide the XP bar when closing menus (e.g. when hacking/lockpicking)");
	g_bAddRGBSliders = ini.GetOrCreate("Tweaks", "bAddRGBSliders", 0, "; add RGB sliders for the main HUD color to the settings menu");
	g_bShowCurrencyInContainers = ini.GetOrCreate("Tweaks", "bShowCurrencyInContainers", 0, "; show Caps in the PipBoy misc tab");
	g_bPickLocksWithoutSkill = ini.GetOrCreate("Tweaks", "bPickLocksWithoutSkill", 0, "; allow picking locks of any level");
	g_bHackTerminalsWithoutSkill = ini.GetOrCreate("Tweaks", "bHackTerminalsWithoutSkill", 0, "; allow hacking terminals of any level");
	g_bImprovedAutosave = ini.GetOrCreate("Tweaks", "bImprovedAutoSave", 0, "; use incremental save slots for autosave, optionally fullsaving every rotation");
	g_bSleepInOwnedBeds = ini.GetOrCreate("Tweaks", "bSleepInOwnedBeds", 0, "; allow sleeping in owned beds");
	g_bJumpingDoesntDropGrabbedItem = ini.GetOrCreate("Tweaks", "bJumpingDoesntDropGrabbedItem", 0, "; stops the grabbed item being dropped when jumping");
	g_bShowWeaponAmmoUseInMenus = ini.GetOrCreate("Tweaks", "bShowWeaponAmmoUseInMenus", 0, "; show the amount of ammo a weapon uses per shot, e.g. Tri-Beam MF Cell x 3");
	g_bQuestTextVisibleWhileAiming = ini.GetOrCreate("Tweaks", "bQuestTextVisibleWhileAiming", 0, "; don't hide the quest/location added text while aiming");
	g_bNoInteriorBlackLoadingScreen = ini.GetOrCreate("Tweaks", "bNoInteriorBlackLoadingScreen", 0, "; remove the black loading screen when loading an interior cell, and prevent actors being faded in");
	g_bFireWhileLanding = ini.GetOrCreate("Tweaks", "bAllowFiringWhileLanding", 0, "; allows firing weapons while lower body animations are playing");
	g_bListMissingModsOnLoad = ini.GetOrCreate("Tweaks", "bListMissingModsOnLoad", 0, "; list missing mods in the \"Content is Missing\" popup when loading a save");
	g_bDecreasedDialogueClickDelay = ini.GetOrCreate("Tweaks", "bDecreasedDialogueClickDelay", 0, "; half the 500ms delay before allowing clicking in the dialogue menu");
	g_bDescriptiveMarkerAddedMessage = ini.GetOrCreate("Tweaks", "bDescriptiveMarkerAddedMessage", 0, "; add the marker location name to the \"Marker Added\" notification at the HUD");
	g_bDisableLoadingScreenTips = ini.GetOrCreate("Tweaks", "bDisableLoadingScreenTips", 0, "; removes the tips from the loading screens");
	g_bDisableTutorialMessages = ini.GetOrCreate("Tweaks", "bDisableTutorialMessages", 0, "; disables hardcoded one-time tutorial messages, e.g. hacking, lockpick, pipboy");
	g_bHackingImproved = ini.GetOrCreate("Tweaks", "bImprovedHacking", 0, "; improves various aspects of the Hacking minigame");
	g_bUltrawideSupport = ini.GetOrCreate("Tweaks", "bUltrawideSupport", 0, "; fixes a black rectangle when loading and incorrect FOV in some menus when in (21:9) resolution");
	g_bDontMirrorTexturesInRAM = ini.GetOrCreate("Tweaks", "bDontMirrorTexturesInRAM", 0, "; prevents mirroring of VRAM textures in RAM to save memory");
	g_bCacheQuestAndNoteMenu = ini.GetOrCreate("Tweaks", "bCacheQuestAndNoteMenu", 0, "; speed up the quest and note menus by only recreating them if your quest/notes state has changed");
	g_bNoteMenuShowSeparateMenu = ini.GetOrCreate("Tweaks", "bNoteMenuShowSeparateMenu", 0, "; show the scroll menu when clicking on a note in the PipBoy");
	g_bCustomScreenshotFormat = ini.GetOrCreate("Tweaks", "bCustomScreenshotFormat", 0, "; automatically convert taken screenshots into various formats e.g. jpg");
	g_bDontShowContainerAfterLockpick = ini.GetOrCreate("Tweaks", "bDontShowContainerAfterLockpick", 0, "; stop the container menu showing automatically when opening with lock-pick or a key");
	g_bSortNotesTab = ini.GetOrCreate("Tweaks", "bSortPipboyNotes", 0, "; sort the Pipboy Notes tab");
	g_bSortQuestsTab = ini.GetOrCreate("Tweaks", "bSortPipboyQuests", 0, "; sort the Pipboy Quests tab");
	g_bNoSkillBooksAbove100 = ini.GetOrCreate("Tweaks", "bNoSkillBooksAbove100", 0, "; prevent consumption of books if skill level is already at 100");
	g_bOnlyChangeCameraHeightIfPOVKeyHeld = ini.GetOrCreate("Tweaks", "bOnlyChangeCameraHeightIfPOVKeyHeld", 0, "; scrolling only changes camera height if the 'Change View' key is held");
	g_bCompareWeaponStats = ini.GetOrCreate("Tweaks", "bCompareWeaponStats", 0, "; show - and + on weapon DPS/DAM relative to the equipped weapon");
	g_bCompareArmorStats = ini.GetOrCreate("Tweaks", "bCompareArmorStats", 0, "; show - and + on armor DT and DR relative to the equipped armors");
	g_bHUDShowRegionNames = ini.GetOrCreate("Tweaks", "bHUDShowRegionNames", 0, "; show interior cell names in the HUD region text where the \'Mojave Wasteland\' text is");
	g_bWeightlessItems = ini.GetOrCreate("Tweaks", "bWeightlessItems", 0, "; makes items weightless, options for each category");
	g_bCookableGrenades = ini.GetOrCreate("Tweaks", "bCookableGrenades", 0, "; holding the attack button for grenades decreases their detonation timer");
	g_bUseFirstPersonEmptyClipSound = ini.GetOrCreate("Tweaks", "bUseFirstPersonEmptyClipSound", 0, "; always use the first person sound when attempting to fire with an empty clip");
	g_bLevelUpScrollWheelSupport = ini.GetOrCreate("Tweaks", "bLevelUpScrollWheelSupport", 0, "; adds scrollwheel support when allocating skill points");
	g_bKeepHolotapePlayingWhenSelectingOtherNotes = ini.GetOrCreate("Tweaks", "bKeepHolotapePlayingWhenSelectingOtherNotes", 0, "; don't stop the current holotape when viewing other notes");
	g_bHideUnknownNPCNames = ini.GetOrCreate("Tweaks", "bHideUnknownNPCNames", 0, "; hide NPC names on the prompt if they haven't spoken to the player");
	g_bUnspokenNPCIndicator = ini.GetOrCreate("Tweaks", "bUnspokenNPCIndicator", 0, "; add a * to the prompt for NPCs who haven't been spoken to");
	g_bHideInvisibleUndiscoveredLocations = ini.GetOrCreate("Tweaks", "bHideInvisibleUndiscoveredLocations", 0, "; only show unvisited locations on the compass if they are marked on the map");
	g_bPauseOnSaveLoad = ini.GetOrCreate("Tweaks", "bPauseOnSaveLoad", 0, "; automatically pause the game when a save is loaded");
	g_bIgnoreCompanionsVATS = ini.GetOrCreate("Tweaks", "bIgnoreCompanionsVATS", 0, "; remove companions from VATS");
	g_bNoLTRTOnPipboy = ini.GetOrCreate("Tweaks", "bNoLTRTOnPipboy", 0, "; remove the LT/RT from the Pip-Boy texture when a controller is connected");
	g_bSightingNodeSupport = ini.GetOrCreate("Tweaks", "bSightingNodeSupport", 0, "; adds support for New Vegas' ##SightingNode system for ironsight aiming");
	g_bQueueSemiAutoShots = ini.GetOrCreate("Tweaks", "bQueueSemiAutoShots", 0, "; significantly improve semi-auto weapons by queueing a shot if clicking in the last 700ms of the anim, and fix a bug where they wouldn't fire if clicking at the end of the anim");
	g_bLocationalMeleeDamage = ini.GetOrCreate("Tweaks", "bLocationalMeleeDamage", 0, "; make melee and unarmed damage use body part damage multipliers");
	g_bNoPlayerNameLimit = ini.GetOrCreate("Tweaks", "bNoPlayerNameLimit", 0, "; remove the limit on the number of characters in the player's name");
	g_bLockpickRememberBobbyPinAngle = ini.GetOrCreate("Tweaks", "bLockpickRememberBobbyPinAngle", 0, "; don't reset the bobby pin angle when it breaks");

	g_bShowNameOnDeadNPCs = ini.GetOrCreate("NPC Names", "bShowNameOnDeadNPCs", 1, "; show names on dead NPCs even if they haven't spoken to the player");

	g_bPrintToConsole = ini.GetOrCreate("Screenshot Popup", "bPrintToConsole", 1, "; print the message to console");

	g_bPatchGood = ini.GetOrCreate("Karma Messages", "bRemoveGood", 1, "; prevent good karma messages and sounds");
	g_bPatchEvil = ini.GetOrCreate("Karma Messages", "bRemoveEvil", 1, "; prevent bad karma messages and sounds");

	g_bPatchCritical = ini.GetOrCreate("Cripple-Critical Messages", "bPatchCritical", 1, NULL);
	g_bPatchCripple = ini.GetOrCreate("Cripple-Critical Messages", "bPatchCripple", 1, NULL);

	g_bPatchAimingMelee = ini.GetOrCreate("Aiming Speed", "bPatchMelee", 1, "; remove melee penalty");
	g_bPatchAimingNonMelee = ini.GetOrCreate("Aiming Speed", "bPatchNonMelee", 1, "; remove non-melee penalty");

	g_bDisableFirstToThird = ini.GetOrCreate("Scrollwheel POV", "bDisableFirstToThird", 1, NULL);
	g_bDisableThirdToFirst = ini.GetOrCreate("Scrollwheel POV", "bDisableThirdToFirst", 1, NULL);

	g_fWaitTime = ini.GetOrCreate("Sleep Wait", "iWaitTimeMS", 300, NULL) / 1000.0;

	g_bPipBoyCombatShowMessage = ini.GetOrCreate("No Pipboy In Combat", "bShowMessage", 1, NULL);
	g_bPipboyUseActionPoints = ini.GetOrCreate("No Pipboy In Combat", "bAllowPipboyUsingActionPoints", 0, NULL);
	g_iPipboyAPCost = ini.GetOrCreate("No Pipboy In Combat", "bPipboyAPCost", 50, NULL);

	g_iJumpAPCost = ini.GetOrCreate("Jumping Costs AP", "iJumpAPCost", 20, NULL);
	g_bJumpWithoutEnoughAP = ini.GetOrCreate("Jumping Costs AP", "bJumpWithoutEnoughAP", 1, NULL);

	g_iCombatXPDelay = ini.GetOrCreate("Combat XP", "iCombatXPDelayMS", 3000, NULL);

	g_bRemoveTag = ini.GetOrCreate("No Skill Tags", "bRemoveTag", 1, "; whether the whole tag should be removed, or just the percentage");

	g_iEncumberedAPDrain = ini.GetOrCreate("Over Encumbered", "iAPDrainCost", 1, NULL);
	g_iEncumberedAPDrainMS = ini.GetOrCreate("Over Encumbered", "iAPDrainIntervalMS", 100, NULL);
	g_iEncumberedJumpAPCost = ini.GetOrCreate("Over Encumbered", "iJumpAPCost", 5, NULL);
	g_bEncumberedJumpWithoutEnoughAP = ini.GetOrCreate("Over Encumbered", "bJumpWithoutEnoughAP", 1, NULL);
	g_bRemoveEncumbranceMessage = ini.GetOrCreate("Over Encumbered", "bRemoveEncumbranceMessage", 0, NULL);

	g_iHeapSizeInMB = ini.GetOrCreate("Heap", "iHeapSizeInMB", 400, "; heap size, capped at 768");

	g_iDisableCollisionKey = ini.GetOrCreate("Disable Collision", "iDisableCollisionKey", 49, "; DirectX scancode of key") + isHeldOffset; // 'N' key default

	g_iCompassHeight = ini.GetOrCreate("Compass Height Indicator", "iHeightThreshold", 200, NULL);

	g_iConsoleKey = ini.GetOrCreate("Hotkeys", "iConsoleKey", 41, "; replaces the vanilla hotkey (~)");

	g_bUnnameUnvisitedCells = ini.GetOrCreate("Unvisited Cell Indicator", "bUnnameUnvisitedCells", 0, "; show a * on unvisited cells");
	g_bPatchRespawnedCellName = ini.GetOrCreate("Unvisited Cell Indicator", "bPatchRespawnedCellName", 0, "; show a + on respawned cells");

	g_bNoSpaceClosesContainer = ini.GetOrCreate("WASD Menus", "bNoSpaceClosesContainer", 1, "; stops the spacebar key closing container menus");
	g_bInventorySelectionAlwaysVisible = ini.GetOrCreate("WASD Menus", "bInventorySelectionAlwaysVisible", 1, "; stops the inventory selection disappearing when activating an item");

	g_bFastExit = ini.GetOrCreate("Tick Fix", "bFastExit", 1, "; exit the game instantly when closing");
	g_bGetTickCountFix = ini.GetOrCreate("Tick Fix", "bGetTickCountFix", 1, "; fix 59hz microstutter bug");
	g_bFastResolution = ini.GetOrCreate("Tick Fix", "bFastResolution", 0, NULL);
	g_bRemoveRCSafeGaurd = ini.GetOrCreate("Tick Fix", "bRemoveRCSafeGuard", 0, "; removes an unnecessary critical section to improve performance");

	g_iControllerDeadzone = ini.GetOrCreate("Controller Deadzone", "iControllerDeadzone", 0, "; deadzone value, set above zero if your character moves without the sticks being moved");
	g_ufControllerDeadzone = g_iControllerDeadzone;
	g_fControllerDeadzone = g_iControllerDeadzone;

	g_bDisableHitShaderOnlyInGodmode = ini.GetOrCreate("Hit Shader", "bOnlyDisableInGodmode", 0, NULL);

	g_bAllowBackwardsAutowalk = ini.GetOrCreate("Better Autowalk", "bAllowBackwardsAutowalk", 0, "; allows backwards autowalking");
	
	ini.SetValue("GameSettings", NULL, NULL, "; Modify Game-Settings (after ESPs have loaded)");

	g_bQuickUseBooks = ini.GetOrCreate("Quick Use", "bBookSupport", 0, "; adds support for books");

	g_iAutosaveTimeMS = ini.GetOrCreate("Save Manager", "iAutoSaveTimer", 0, "; delay between autosaves in seconds") * 1000;
	g_iMaxAutosaveCount = ini.GetOrCreate("Save Manager", "iMaxAutoSaveCount", 3, "; number of autosave slots, when the max slot is reached it will begin overwriting from slot 0");
	g_bPeriodicFullsave = ini.GetOrCreate("Save Manager", "bPeriodicFullsave", 0, "; fullsave every time the max slot is reached");
	g_iReloadCurrentSaveKey = min(255, max(0, ini.GetOrCreate("Save Manager", "iReloadCurrentSaveKey", 0, "; hotkey to reload the current loaded save (as if the player died)")));
	g_iCreateSaveKey = min(255, max(0, ini.GetOrCreate("Save Manager", "iCreateSaveKey", 0, "; hotkey to create a fullsave")));
	g_iIncrementalSaveKey = min(255, max(0, ini.GetOrCreate("Save Manager", "iIncrementalSaveKey", 0, "; hotkey to create an incremental save")));
	g_iMaxIncrementalSaveCount = ini.GetOrCreate("Save Manager", "iMaxIncrementalSaveCount", 5, "; number of incremental save slots");
	g_iMinAutosaveIntervalMS = ini.GetOrCreate("Save Manager", "iMinAutosaveInterval", 0, "; prevent autosaves within this time of each other (in seconds)") * 1000;
	g_iAutoSaveIndex = ini.GetOrCreate("Save Manager", "_iAutoSaveIndex", 0, "; internal counter for autosave index, do not edit");
	g_iIncrementalSaveIndex = ini.GetOrCreate("Save Manager", "_iIncrementalSaveIndex", 0, "; internal counter for incremental save index, do not edit");

	g_bZoomableNonScopedWeapons = ini.GetOrCreate("Adjustable Zoom", "bZoomableNonScopedWeapons", 0, "; allow zooming on non-scoped weapons");
	g_bSmoothScrollZoom = ini.GetOrCreate("Adjustable Zoom", "bSmoothScrollZoom", 1, "; apply smoothing to the change in zoom");
	g_fScopeZoomRate = ini.GetOrCreate("Adjustable Zoom", "fZoomRate", 0.025, "; rate at which weapons are zoomed");
	// multiply by 4 because the zoom is done once instantly instead of using a buffer over 4 frames
	if (!g_bSmoothScrollZoom) g_fScopeZoomRate *= 4;
	g_fShiftZoomModifier = ini.GetOrCreate("Adjustable Zoom", "fShiftZoomModifier", 2.0, "; multiplier applied to zoom rate while shift is held");
	g_bResetZoomOnWeaponChange = ini.GetOrCreate("Adjustable Zoom", "bResetZoomOnWeaponChange", 1, "; resets the current zoom when changing weapons");
	g_iScopeResetTimeMS = ini.GetOrCreate("Adjustable Zoom", "iScopeResetTimeMS", 0, "; resets the current zoom if unscoped for this long, set to 0 to disable");
	if (g_iScopeResetTimeMS == 0) g_iScopeResetTimeMS = INT_MAX;
	g_bZoomBinocularsOnly = ini.GetOrCreate("Adjustable Zoom", "bBinocularsOnly", 0, "; only allow zooming with binoculars");
	g_fMinScopeFOV = ini.GetOrCreate("Adjustable Zoom", "fMinFOV", 7.5, "; minimum scope FOV (max-zoom)");
	g_fMaxScopeFOV = ini.GetOrCreate("Adjustable Zoom", "fMaxFOV", 75.0, "; maximum scope FOV (min-zoom)");
	g_fMinScopeZoomMult = ini.GetOrCreate("Adjustable Zoom", "fMinFOVMult", 0.0F, "; minimum multiplier applied to weapon FOV (max-zoom)");
	g_fMaxScopeZoomMult = ini.GetOrCreate("Adjustable Zoom", "fMaxFOVMult", 10.0F, "; maximum multiplier applied to weapon FOV (min-zoom)");

	g_bHackingNoSingleCharacterAttempts = ini.GetOrCreate("Hacking", "bNoSingleCharacterAttempts", 1, "; prevent single character attempts, i.e. clicking on \"/\" won't use an attempt");
	g_bHackingRemoveDudIfAllowanceFull = ini.GetOrCreate("Hacking", "bRemoveDudIfAllowanceFull", 1, "; remove a dud instead of replenishing allowance if allowance is already full");
	g_bHackingNoAllowRepeatWords = ini.GetOrCreate("Hacking", "bNoAllowRepeatWords", 1, "; prevent attempts at guessing the same word");
	g_bHackingNoSpecialInputPrinting = ini.GetOrCreate("Hacking", "bNoSpecialInputPrinting", 0, "; don't print the clicked on string with the \"Dud removed\" and \"Allowance replenished\" messages");

	g_bAudioDistortion = ini.GetOrCreate("Tweaks", "bNoAudioDistortion", 0, "; eliminate NPC speech distortion caused by headwear");
	g_bDeepFryAudio = ini.GetOrCreate("Audio Distortion", "bDeepFried", 0, "; distorts all sounds");

	g_fUltrawideMenuFOVScale = ini.GetOrCreate("Ultrawide Support", "fMenuFOVScale", 0.9972F, "; fov scale applied to menus and scope zoom, vanilla is 0.75");

	g_bScreenshotCopyToClipboard = ini.GetOrCreate("Screenshot Format", "bCopyToClipboard", 1, "; copies the screenshot to the clipboard");
	g_iScreenshotExtension = ini.GetOrCreate("Screenshot Format", "sExtension", "Jpg", "; format - jpg, tiff, bmp, png")[0];
	g_iScreenshotJpgQuality = ini.GetOrCreate("Screenshot Format", "iJpgQuality", 100, "; jpg quality (0-100)");
	g_iScreenshotTiffCompression = ini.GetOrCreate("Screenshot Format", "sTiffCompression", "None", "; tiff compression - None, Rle, LZW")[0];
	g_iScreenshotTiffColorDepth = ini.GetOrCreate("Screenshot Format", "iTiffColorDepth", 32, "; tiff color depth");

	g_iNoteSortingMode = ini.GetOrCreate("Note Sorting", "iNoteSortingMode", 0, "; sorting mode, see readme for details");
	g_iQuestSortingMode = ini.GetOrCreate("Quest Sorting", "iQuestSortingMode", 0, "; sorting mode, see readme for details");

	g_bRegionNamesUpdateNearMapMarkers = ini.GetOrCreate("Region Names", "bRegionNamesUpdateNearMapMarkers", 0, "; show the name of map markers when approaching them");

	g_bNoteMenuRequireShiftHeld = ini.GetOrCreate("Note Menu", "bRequireShiftHeld", 0, "; require the shift key to be held to show the note menu");

	g_bWeightlessArmor = ini.GetOrCreate("Weightless Items", "bArmor", 1, NULL);
	g_bWeightlessAid = ini.GetOrCreate("Weightless Items", "bAid", 1, NULL);
	g_bWeightlessWeapons = ini.GetOrCreate("Weightless Items", "bWeapons", 1, NULL);
	g_bWeightlessMisc = ini.GetOrCreate("Weightless Items", "bMisc", 1, NULL);

	g_bDisableGrenadeDistanceIncrease = ini.GetOrCreate("Cookable Grenades", "bDisableGrenadeDistanceIncrease", 1, "; always throw grenades the same distance regardless of time held");
	g_bOvercookedGrenadesExplode = ini.GetOrCreate("Cookable Grenades", "bOvercookedGrenadesExplode", 1, "; overcooked grenades will explode in your hand");
	g_fMinGrenadeTimer = ini.GetOrCreate("Cookable Grenades", "fMinGrenadeTimer", 0.0F, "; minimum detonation timer for thrown grenades");
	g_bCookableGrenadesPlaySound = ini.GetOrCreate("Cookable Grenades", "bPlaySound", 1, "; play a sound every second a grenade is held");
	g_bGrenadeTimerCountdown = ini.GetOrCreate("Cookable Grenades", "bTimerCountdown", 1, "; play the sound for the last 3 seconds of the timer");
	g_sCookableGrenadesPlaySoundName = strdup(ini.GetOrCreate("Cookable Grenades", "sSoundName", "UIPipBoyHolotapeStart", "; editor ID of the sound to play"));
	g_sCookableGrenadesPlaySoundNameAlt = strdup(ini.GetOrCreate("Cookable Grenades", "sSoundNameAlt", "UIPipBoyHolotapeStop", "; editor ID of the sound to play for the final second when using countdown"));

	g_bManualReloadPreventAutoFiringAnim = ini.GetOrCreate("Manual Reload", "bPreventFiringAnimWhenEmpty", 1, "; prevents the firing animation when the clip is emptied");
	g_iManualReloadClipSizeThreshold = ini.GetOrCreate("Manual Reload", "iAutoReloadClipSizeThreshold", 0, "; weapons with clips this size and below will reload automatically");
	g_bManualReloadPlayNoAmmoSound = ini.GetOrCreate("Manual Reload", "bAutoWeaponsPlayEmptyClipSound", 1, "; play the empty clip sound when the clip is emptied for automatic weapons");

	g_bInteriorTransitionFadeIn = ini.GetOrCreate("Interior Transition", "bFadeIn", 1, NULL);

	g_fSmootherIronsightsLerpRate = 1000.0F / (max(1, ini.GetOrCreate("True Iron Sights", "iAimTransitionTimeMS", 225, "; time taken to transition between the camera positions")));
	g_iIronsightsCameraEasingFunction = ini.GetOrCreate("True Iron Sights", "iEasingFunction", 1, "; which easing function will be applied to the movement (listed in the readme)");
	g_bIronsightsKeepCrosshair = ini.GetOrCreate("True Iron Sights", "bKeepCrosshair", 0, "; keep the crosshair visible when aiming weapons with true ironsights");

	ini.SaveFile(iniPath, false);
}

int GetOrCreateHotkey(CSimpleIniA* ini, char* name, char* comment)
{
	int hotkey = ini->GetOrCreate("Hotkeys", name, 0, comment);
	if (hotkey < 0 || hotkey > 255) hotkey = 0;
	return hotkey;
}