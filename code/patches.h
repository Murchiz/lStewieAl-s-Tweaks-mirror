#pragma once
void patchChangePOV()
{
	if (g_bDisableFirstToThird) SafeWrite8(0x77C3B3, 0xEB);
	if (g_bDisableThirdToFirst) SafeWrite8(0x77C355, 0xEB);
}

void patchLockpickDebug()
{
	SafeWrite32(0x65C037, 0x9090E8D9);
}

void patchPipboyCombat()
{
	WriteRelCall(0x628FCE, UInt32(TryOpenPipboyHook));
	WriteRelCall(0x629015, UInt32(TryOpenPipboyHook));
}

void patchManualReload()
{
	WriteRelJump(0x715A45, UInt32(HookAmmoCall));
}

void patchGoodKarma()
{
	//	0076CAA9 - jnl 0076CBC1
	SafeWriteBuf(0x76CAA9, "\x0F\x8D\x12\x01\x00\x00", 6);
}
void patchBadKarma()
{
	// 0076CAAF
	WriteRelJump(0x76CAAF, 0x76CBC1);
}

void patchBothKarma()
{
	WriteRelJump(0x76CAA9, 0x76CBC1);
}

void patchKarmaMessages()
{
	if (g_bPatchEvil && g_bPatchGood) patchBothKarma();
	else
	{
		if (g_bPatchEvil) patchBadKarma();
		if (g_bPatchGood) patchGoodKarma();
	}
}

void patchXP()
{
	WriteRelJump(0x648AA8, 0x6495B1);
}

void patchJumpWhileAiming()
{
	//0x789E1A - je 0x789E7D
	SafeWrite8(0x789E1A, 0xEB);
}

void patchAltTabPause()
{
	//0x6E5227 - je 0x6E526C
	SafeWrite16(0x6E5227, 0x9090);
}

void patchMidairWait()
{
	//0x789FE7 - je 0x78A098
	SafeWriteBuf(0x789FE7, "\x90\x90\x90\x90\x90\x90", 6);
}

void patchCrippleCritical()
{
	// remove calls to QueueUIMessage
	if (g_bPatchCripple)  WriteRelJump(0x717F73, 0x71801D);
	if (g_bPatchCritical) WriteRelJump(0x71CAED, 0x71CBCB);
}

void patchAimingSpeed()
{
	if (g_bPatchAimingMelee) SafeWriteBuf(0x7897E6, "\x90\x90\x90\x90\x90\x90", 6);
	if (g_bPatchAimingNonMelee) SafeWrite16(0x789805, 0x9090);
}

void patchBetterAutoWalk()
{
	// completely replace vanilla autowalk handling
	WriteRelCall(0x788E3D, UInt32(HandleAutowalk));
	WriteRelJump(0x788E3D + 5, 0x788EBB);
}

void patchSpeechChecks()
{
	if (g_bRemoveTag) WriteRelJump(0x63E5E6, 0x63E463);
	else NopFunctionCall(0x63E6CE);
}

void patchScreenshotPopup()
{
	//0x6EFFE8 call 0x61B850
	if (g_bPrintToConsole) WriteRelCall(0x6EFFE8, UInt32(Console_Print));
	else NopFunctionCall(0x6EFFE8);
}

void patchStatTracking()
{
	// add ret at the start of the function so it does nothing.
	SafeWrite32(0x48C3A0, 0x909090C3);
}

void patchStatLoadingScreen()
{
	SafeWrite8(0x6587C5, 0xD8);
}

void patchStats()
{
	patchStatTracking();
	patchStatLoadingScreen();
}

void patchContainerQtt()
{
	WriteRelJump(0x66AD14, UInt32(QttMenuEnableWheelHook));
	WriteRelJump(0x63BD80, UInt32(hookQttContainer));
	WriteRelJump(0x654C57, UInt32(hookQttInventory));
	WriteRelJump(0x634BD9, UInt32(hookQttBarter));
}

void patchCombinedCombatXP()
{
	WriteRelJump(0x648A4A, UInt32(ShowXPHook));
	SafeWrite8(0x648A4F, 0x90);
}

void patchConsoleKeypad()
{
	WriteRelJump(0x620B22, UInt32(CheckNumpadKeys));
}

void patchSitWait()
{
	WriteRelJump(0x78A082, UInt32(checkSittingSleepWaitHook));
}

void patchHeapSize()
{
	if (g_iHeapSizeInMB < 0) g_iHeapSizeInMB = 0;

	if (g_iHeapSizeInMB > MAX_HEAP_INITAL_ALLOC)
	{
		g_iHeapSizeInMB = MAX_HEAP_INITAL_ALLOC;
	}
	SafeWrite32(0x6E227B, g_iHeapSizeInMB * 1024 * 1024);
}

void patchSleepWait()
{
	WriteRelJump(0x00674A19, UInt32(SleepWaitHook));
}

void patchExtraSpaceInDialogue()
{
	SafeWriteBuf(0xE05050, "\x25\x73\x00", 3);
}

void patchJumpWhileOverencumbered()
{
	SafeWriteBuf(0x789D6F, "\x90\x90\x90\x90\x90\x90", 6);
}

void patchOverencumbered76()
{
	/* the movement flags are checked a frame late because the code that sets them is after the encumberment check and I don't want to rearrange the function */
	WriteRelJump(0x789A5F, UInt32(onSetMovementFlagsHook));

	WriteRelJump(0x7897EC, UInt32(overEncumberedMovementHook));
	WriteRelJump(0x789D61, 0x789D75); // skip initial encumberment check for jumping since it's done in the hooks instead

	WriteRelJump(0x789E6F, UInt32(overEncumberedJumpHook));
	WriteRelJump(0x789E91, UInt32(overEncumberedJumpHook));

	if (g_bRemoveEncumbranceMessage) SafeWrite8(0x6F95C2, 0xEB);
}

void patchJumpingAP()
{
	WriteRelJump(0x789E77, UInt32(hookJumpCheckAP));

	// jump to the other hook
	SafeWrite32(0x789E99, 0xDAEBC289);
}

void patchAmmoGodmode()
{
	WriteRelJump(0x706ADA, UInt32(ammoCheckGodMode));
}

void patchPipboyLight()
{
	SafeWrite8(0x78231B, 0xEB);
}

void patchLockpickMouseCheck()
{
	WriteRelJump(0x65A254, UInt32(lockpickInputHook));
}

void patchActivateWhileAnimPlays()
{
	SafeWriteBuf(0x78A7C8, "\x90\x90\x90\x90\x90\x90", 6);
}

void patchAddDisableCollisionKey()
{
	WriteRelJump(0x78A121, UInt32(PlayerCollisionHook));
}

void patchCompassHeight()
{
	WriteRelJump(0x64CE37, UInt32(CompassUIPathHook));
}

void patchDeathCam()
{
	WriteRelJump(0x78B20C, UInt32(DeathCamHook));
}

void patchInteriorCellPrompt()
{
	if (g_bUnnameUnvisitedCells) cellIsUnvisitedPrompt = "%s %s...";
	WriteRelJump(0x64ACA4, UInt32(SetDoorStringHook));
}

void patchRemoveDownloadsButton()
{
	WriteRelJump(0x681FC6, 0x68204A);
}

/* the patched function would wait some amount of time after hacking, this hook reduces it by 2500ms  */
void patchFasterHackingToComputerTransition()
{
	WriteRelJump(0x641B59, UInt32(ComputerCheckWaitTimeHook));
}

void patchEquipBrokenItems()
{
	// weapons
	SafeWrite16(0x713649, 0x9090);

	// armor
	SafeWrite8(0x7136F4, 0xEB);
}

void patchPlaceMarkerPopup()
{
	WriteRelJump(0x667EDC, UInt32(PlaceMarkerHook));
}

void patchSneakBounds()
{
	WriteRelJump(0x8EF4D5, UInt32(InitControllerShapeHook));

	WriteRelCall(0x65233F, UInt32(SneakBoundingBoxFixHook));
	SafeWriteBuf(0x652344, "\x84\xC0\x90\x90\x90", 5); // replace test eax, 0x400 with test al, al
}

void patchDeselectQuests()
{
	WriteRelJump(0x6677D7, UInt32(QuestSelectHook));
}

void patch24HourClock()
{
	SafeWrite8(0x6748A5, 0xEB);
	SafeWrite8(0x6748B9, 0xEB);
	SafeWrite8(0xE07713, '\0');
}

void patchTickFix()
{
	if (g_bFastExit) WriteRelJump(0x6EED54, UInt32(FastExit));
	if (g_bGetTickCountFix) HookGetTickCount();
	if (g_bRemoveRCSafeGaurd) RemoveRenderer180CriticalSections();
}

void patchRemoveCompassEdgeFade()
{
	SafeWrite8(0x64C6A4, 0xEB); // locations
	SafeWrite8(0x64CF9E, 0xEB); // NPCs
	SafeWrite8(0x64CBD1, 0xEB); // Player placed marker
}

void patch12HourPipboyClock()
{
	WriteRelJump(0x667485, UInt32(PipboyClockHook));
	SafeWrite8(0x6674A2, 0x18); // add esp to account for additional pushed arg
}

void patchEscapeKeyInSettingsMenu()
{
	WriteRelJump(0xBE9AAF, 0xBE9AD7); // allow 1-8 buttons to be rebound
	WriteRelJump(0x67F703, 0x67F752); // show 1-8 hotkeys in menu

	WriteRelJump(0x680245, UInt32(SettingsMenuHook));
}

void patchQttMenuEnableWheel()
{
	WriteRelJump(0x66AD14, UInt32(QttMenuEnableWheelHook));
}

void patchWASDAsArrowKeys()
{
	WriteRelJump(0x628BA0, UInt32(HookArrowKeys));
	WriteRelJump(0x628B4C, UInt32(inputSkipArrowCheckHook));
	WriteRelJump(0x628B9B, UInt32(inputSoundSkipArrowCheckHook));

	// allow space as a key by stopping the MessageMenu returning that it handled the key
	SafeWrite8(0x669598, 0);

	WriteRelJump(0x620B92, UInt32(HookShouldRepeatKey));
	WriteRelJump(0x61E5CE, UInt32(HookEndRepeatingKey));

	if (g_bNoSpaceClosesContainer)
	{
		// skip check that closes containers when space is pressed
		SafeWrite8(0x63A647, 0xEB);
	}

	// make left/right arrows jump up/down a page in dialogue menus by patching switch table offsets
	SafeWrite8(0x63DC12, 0x3);
	SafeWrite8(0x63DC13, 0x2);
	SafeWrite8(0x63DC1C, 0x2);
	SafeWrite8(0x63DC1D, 0x3);

	if (g_bInventorySelectionAlwaysVisible)
	{
		// fix activating making the selection dissapear in menus
		SafeWrite16(0x633235, 0x9090);
		SafeWrite8(0x63323E, 0xEB);
	}

	// show the save's image in the SaveLoad menu regardless of whether it is mouse hovered over
	WriteRelJump(0x67EBD6, 0x67EC2F);

	// use built in debounce when a menu is freed to stop the MenuMode button, allowing Tab to close Quantity Menu without closing the pipboy
	WriteRelJump(0xBFD1CB, 0xBFD1D4);

	// Add keyboard input event handler to TutorialMenu vtable
	SafeWrite32(0xE045FC, UInt32(TutorialMenu__HandleSpecialInputKey));

	// Add special input event handler to VATSMenu vtable
	SafeWrite32(0xE0490C, UInt32(VATSMenu__HandleSpecialInputKey));

	// Add Spacebar to accept
	WriteRelCall(0x695F80, UInt32(VATSCheckIsSpaceBarPressed));

	// stop mouse taking priority after an arrow key has been used
	WriteRelCall(0x62620E, UInt32(InterfaceManager__HandleKeyPressHook));
}

void patchCustomHotkeys()
{
	/* rebind console key */
	SafeWrite32(0xBE9890, g_iConsoleKey + 0x19F8);
	SafeWrite32(0xBE9898, g_iConsoleKey + 0x18F8);
}

void patchLocalMapCellIcons()
{
	WriteRelJump(0x6659D2, UInt32(RenderLocalMapCellIconHook));
}

void patchAddWeaponConditionBuffer()
{
	WriteRelJump(0x583A7A, UInt32(WeaponDamageHealthHook));
	WriteRelJump(0x583CB2, UInt32(WeaponDPSHealthHook));
}

void addPlayerCharacterFunctionHook()
{
	WriteRelCall(0x788E13, UInt32(PCFunctionHook));
}

void patchImprovedAutosave()
{
	SafeWriteBuf(0x4B8E56, "\x90\xC6\x41\x0E\x3C\x90\x90\x90\x90\x90", 10); // g_saveGameManager->autoSaveTimer = 0x3C;
	WriteRelJump(0x6D61D0, UInt32(SaveGameManager__DoAutoSave));
	WriteRelJump(0x6D6237, UInt32(AutoSaveHookRequest)); // make the autosave timer increase to 120 frames if an autosave was attempted while a loading menu was active
}

void patchHoldingJumpKeepsJumping()
{
	SafeWrite8(0x789D4F, 0);
}

void patchRemoveSneakLabel()
{
	SafeWrite8(0x652349, 0xEB);
}

void patchPickupPrompt()
{
	WriteRelJump(0x64B968, UInt32(WeightColorHook));
	WriteRelCall(0x48B3DB, UInt32(GetItemWeightHook));
	WriteRelCall(0x64B5D5, UInt32(GetItemValueHook));
	WriteRelJump(0x64BBA5, UInt32(ShowMoreTypesHook));

	// always show weight to 1 decimal place
	SafeWrite16(0x48B47F, 0x9090);
	SafeWrite16(0x48B48A, 0x9090);
}

void noOutOfBoundsPositionReset()
{
	WriteRelJump(0x8F9CAD, UInt32(OutOfBoundsTCLCheck));
}

void refreshPlayerScaleOnPOVChange()
{
	WriteRelJump(0x770573, UInt32(SwitchPOVHook));
}

void patchQuickUse()
{
	// AlchemyItem
	SafeWrite32(0xDB33D8, UInt32(TESBoundObject__Activate__QuickUse));

	// TESObjectWEAP
	SafeWrite32(0xDCB5A0, UInt32(TESBoundObject__Activate__QuickUse));

	// TESObjectARMO
	SafeWrite32(0xDC9808, UInt32(TESBoundObject__Activate__QuickUse));

	if (g_bQuickUseBooks)
	{
		// TESObjectBOOK
		SafeWrite32(0xDC9B58, UInt32(TESBoundObject__Activate__QuickUse));

		// change the pickup prompt from take to read if holding shift
		WriteRelJump(0x64B1E8, UInt32(PickupPromptTakeBookHook));
	}

	// make the game reevaluates the hud string if the state of the shift key changed
	WriteRelJump(0x64A1B8, UInt32(ShouldCalculateHudPromptHook));
	WriteRelCall(0x64AFD9, UInt32(StealItemPromptHook));
	WriteRelJump(0x64B264, UInt32(TakeItemPromptHook));

	// remove some check that could cause crashes when re-evaluating the hud prompt
	WriteRelJump(0x64A332, 0x64A428);
	SafeWrite8(0x64A372, 0xCA);
}

void patchContinueButtonNoConfirm()
{
	WriteRelCall(0x6808E2, 0x680CB0);
	WriteRelJump(0x6808E2 + 5, 0x680913);
}

void hideEquippedItemsInContainers()
{
	WriteRelJump(0x63AB22, UInt32(InventoryCheckIsItemWornHook));
}

void patchLevelUpMenuPerkPerLevel()
{
	WriteRelJump(0x6573C6, UInt32(LevelUpPerkHook));
}

void addDeferredInitHandler()
{
	// wrap a call in the main loop, restoring it after initialisation is complete
	SafeWrite8(0x6EED1A, 0x90);
	WriteRelCall(0x6EED1B, UInt32(DeferredInitInjector));
}

void patchConsoleNoStoreDuplicates()
{
	// skip saving to history if it's identical to the last command
	WriteRelJump(0x62B878, UInt32(ConsoleSendHook2));
}

void allowKeyboardPauseAndScreenshotWhileControllerConnected()
{
	// allow screenshot when controller connected
	SafeWrite8(0xBE98CA, 0x8F); // replace jne offset to jump to checks for keybinds being pressed

	// allow escape to pause when controller connected
	SafeWrite8(0xBE98E3, 0xC5); // replace je offset if start button on controller was not pressed
}

void useMouseForAimingWithControllerConnected()
{
	// keybinds except movement
	SafeWrite16(0xBE97DC, 0x9090);

	// use mouse instead of right stick for aiming
	SafeWriteBuf(0x77BFE8, "\x30\xC0\x90\x90\x90", 5); // call IsControllerConnected -> xor al, al;
}

void patchDialogNumberHotkeys()
{
	// Add keyboard input event handler to DialogMenu vtable
	SafeWrite32(0xE05034, UInt32(DialogMenu__HandleKeyboardInput));
}

void patchNoAutoContinueDialog()
{
	WriteRelJump(0x63F271, 0x63F44A);
}

void replaceFlycamMovementChecks()
{
	// lea ecx, [esp + 0x10] // the NiPoint3 used for movement
	SafeWriteBuf(0x76F073, "\x8D\x4C\x24\x10", 4);

	// lea edx, [esp + 0x3C] // the translation matrix
	SafeWriteBuf(0x76F073 + 4, "\x8D\x54\x24\x3C", 4);

	WriteRelCall(0x76F073 + 4 + 4, UInt32(FlycamMovementHook));

	// skip over the replaced code 
	SafeWriteBuf(0x76F073 + 4 + 4 + 5, "\x8D\xAB\x20\x07\x00\x00", 6); // lea ebp, dword ptr [ebx + 0x720] - stores &player->flycamPos since it's used later, but mixed in with the skipped over code
	WriteRelJump(0x76F073 + 4 + 4 + 5 + 6, 0x76F297);

	// disable flycam autowalk when starting or stopping flycam
	WriteRelCall(0x520EF5, UInt32(ToggleFlycamHook));
}

void patchUKKeyboard()
{
	SafeWrite8(0x106993B, '#');
	SafeWrite8(0x1069966, '\\');
	SafeWrite8(0x1069A13, '"');
	SafeWrite8(0x1069A38, '@');
	SafeWrite8(0x1069A66, '|');
	SafeWrite8(0x1069A3B, '~');
}

void patchFaterTitleMenu()
{
	// patch jump statement offsets
	SafeWrite8(0x683EBE, 0x67);
	SafeWrite8(0x683F03, 0x0D);
}

void disableControllerDeadzones()
{
	// lockpick rotate
	SafeWrite32(0x65AF34, UInt32(&g_ufControllerDeadzone));

	// lockpick movement
	SafeWrite32(0x65C3E1, UInt32(&g_fControllerDeadzone));

	// map menu zooming
	SafeWrite32(0x65FBF1, UInt32(&g_fControllerDeadzone));

	// moving around
	SafeWrite32(0x7891E1, UInt32(g_iControllerDeadzone));
	SafeWrite32(0x7891F1, UInt32(g_iControllerDeadzone));
	SafeWrite32(0x789203, UInt32(g_iControllerDeadzone));

	// looking around while holding POV
	SafeWrite32(0x77C018, UInt32(g_iControllerDeadzone));
	SafeWrite32(0x77C04E, UInt32(g_iControllerDeadzone));

	// looking around
	SafeWrite32(0x77C0BE, UInt32(g_iControllerDeadzone));
	SafeWrite32(0x77C0D6, UInt32(g_iControllerDeadzone));
}

void keepContainerItemTileWhenLosingHover()
{
	// stub out ContainerMenu::HandleMouseoverAlt
	SafeWriteBuf(0x6398E0, "\xC2\x08\x00", 3); // ret 8

	// BarterMenu
	SafeWriteBuf(0x631F50, "\xC2\x08\x00", 3);
}

void patchDisableGetHitShader()
{
	if (g_bDisableHitShaderOnlyInGodmode)
	{
		WriteRelJump(0x71DAFE, UInt32(GetHitCheckGodmode));
	}
	else
	{
		WriteRelJump(0x71DAFE, 0x71DBBE);
	}
}

void patchZoomingScope()
{
	SafeWriteBuf(0x777E97, "\xE1\xD9\x5C\x24\x1C\x8D\x4C\x24\x1C\x89\xF2", 11); // fabs, fstp [esp + 0x1C]; lea ecx, [esp+0x1C]; mov edx, esi
	WriteRelCall(0x777E97 + 11, UInt32(ScopeZoomHook));
	SafeWriteBuf(0x777E97 + 11 + 5, "\x90\x90\x90\x90\x90", 5);
}

void patchDisableInteriorFog()
{
	SafeWrite8(0x4D4E84, 0xEB); // 10
	SafeWrite8(0x4D4EF9, 0xEB); // 11
	SafeWrite8(0x4D4F39, 0xEB); // 12
	SafeWrite8(0x4D4F79, 0xEB); // 16
}

void patchDisableWeaponFOVZoom()
{
	// replace Actor::IsAiming with HUDMainMenu::IsUsingScope
	WriteRelCall(0x777F5B, 0x61AB20);
}

void patchAddRGBSlidersToSettingsMenu()
{
	WriteRelJump(0x682707, UInt32(StartMenuSetupHUDColorButtonHook));
	WriteRelCall(0x682765, UInt32(SettingsMenuPipboyColorHook));
}

void patchShowCapsInContainers()
{
	SafeWrite16(0x652F86, 0x0FEB);
}

void patchHideEnemyMarkers()
{
	// replace cmp byte ptr [edi + 5] (!isDetected)
	// with cmp word ptr [edi + 4] (!isDetected && !isHostile)
	// replace jne offset to make room for cmp word ptr
	SafeWriteBuf(0x64CD44, "\x66\x83\x7F\x04\x00\x75\x28\x90\x90\x90", 10);
}

void patchKeepXPBarWhenClosingMenus()
{
	// don't hide the XP meter if InterfaceManager::GetTopOfMenuStack was NULL 
	SafeWriteBuf(0x64897F, "\x85\xC0\x74\x24\x90", 5);
}

void patchAllowLockpickWithoutSkill()
{
	SafeWrite8(0x65BEBE, 0xEB);
}

void patchAllowHackingWithoutSkill()
{
	SafeWriteBuf(0x7746BE, "\x5F\x5E\x5B\xB8\x03\x00\x00\x00\xC2\x04\x00", 11);
}

void AddConsoleOpenCloseHooks()
{
	// wraps call to DebugText::GetSingleton
	WriteRelCall(0x62AAD7, UInt32(OnConsoleOpen));
	WriteRelCall(0x62AB23, UInt32(OnConsoleOpen));


	WriteRelCall(0x62AF7D, UInt32(OnConsoleClose));
	WriteRelCall(0x62AFA5, UInt32(OnConsoleClose));
}

void patchConsoleBackground()
{
	if (InjectHUDConsoleBackground())
	{
		AddConsoleOpenCloseHooks();
	}
}

void patchSleepInOwnedBeds()
{
	SafeWrite16(0x4ADEA8, 0x2AEB);
}


void patchDontDropItemWhenJumping()
{
	// remove call to HandleUngrab when jumping
	NopFunctionCall(0x789E9F);
}

void patchShowWeaponAmmoUseInMenus()
{
	WriteRelJump(0x61BF5E, UInt32(FormatWeaponAmmoStringHook));
}

void patchKeepQuestTextVisibleWhenAiming()
{
	WriteRelCall(0x64E289, UInt32(ShouldHideQuestTextHook));
}

void patchInstantInteriorTransition()
{
	// removes a hardcoded 1 second black screen when loading interiors
	SafeWrite8(0x43A3FB, 0x1);

	WriteRelCall(0x78239B, UInt32(OnCellChange));

	// HighProcess + 0x3DC = fade type

	if (g_bInteriorTransitionFadeIn)
	{
		// use fFadeToBlackSeconds for the interior fader
		WriteRelJump(0x43A3F8, UInt32(OnEnterInteriorFadeHook));
	}
}

void patchSaveInventoryScrollPositionWhenClosingPipBoy()
{
	WriteRelCall(0x62298D, UInt32(ClosePipboyHook));
}

void patchWeightlessItems()
{
	if (g_bWeightlessArmor)
	{
		SafeWrite32(0x45C04A, FLDZ_RET); // Armor/Clothing
	}

	if (g_bWeightlessWeapons)
	{
		SafeWrite32(0x45C039, FLDZ_RET); // Weapons And Books
	}

	if (g_bWeightlessMisc)
	{
		SafeWrite32(0x45C040, FLDZ_RET); // Misc, Keys, WeaponMods
	}

	if (g_bWeightlessAid)
	{
		SafeWrite32(0x45C032, FLDZ_RET);
	}

	// hook hud weight calculation
	WriteRelJump(0x47CBC2, UInt32(HUDComputeIndividualItemWeightHook));
}

void patchAllowFiringWhileLanding()
{
	WriteRelCall(0x731B7C, UInt32(CheckAllowAnimHook));
	SafeWrite8(0x731B7C + 5, 0x90);
}

void patchIncludeOffsetInNVACLogs()
{
	if (HMODULE nvac = GetModuleHandleA("nvac.dll"))
	{
		UInt32 patchAddr = UInt32((char*)nvac + 0x13B6);
		if (*(UInt32*)patchAddr == 0xA01C15FF)
		{
			WriteRelCall(patchAddr, UInt32(NVACSetLogLineModuleAddress));
			SafeWrite8(patchAddr + 5, 0x90);
		}
	}
}

void patchPrintMissingModsInWarningPopup()
{
	WriteRelCall(0x6CE49F, UInt32(SaveLoadCannotFindFileHook));

	WriteRelCall(0x6D5872, UInt32(GetMissingModsString));
}

void decreaseDialogueClickingDelay()
{
	// the dialogue menu has a 500ms delay before letting you click on an item after showing the menu, decrease it to 256ms
	SafeWrite8(0x63EF43, 0);
}

void patchCmdShowMapMessage()
{
	// prepend the marker name to the "Map Marker Added" popup
	WriteRelJump(0x526328, UInt32(ShowMapMarkerMessageHook));
}

void patchDisableLoadingTips()
{
	WriteRelJump(0x6588CE, 0x658934);
}

void patchDisableTutorialMessages()
{
	// skip calls to TutorialMenu::Create 

	// Queued Tutorials
	SafeWrite16(0x61ED40, 0x0DEB);
}

void patchImproveHacking()
{
	if (g_bHackingNoSingleCharacterAttempts)
	{
		// change jump offset for if (len(attempt) <= 1) to skip checks/prints
		SafeWrite16(0x6438A0, 0x0650); //  0x64389E -> 0x643EF4
	}

	if (g_bHackingRemoveDudIfAllowanceFull)
	{
		WriteRelCall(0x64391A, UInt32(HackingGetShouldRemoveDudHook));
	}

	if (g_bHackingNoSpecialInputPrinting)
	{
		// change numLines to not include the input string
		SafeWrite8(0x643AF6, 0x1);
		SafeWrite8(0x643A46, 0x2);

		// change LEA offset to not include the input string
		SafeWrite8(0x643B14, 0x18);
	}

	if (g_bHackingNoAllowRepeatWords)
	{
		WriteRelCall(0x643763, UInt32(HackingMenuFreeHook));
		WriteRelJump(0x64387F, UInt32(HackingMenuCheckStringHook));
	}
}

void setShouldDistortAudio()
{
	if (g_bDeepFryAudio)
	{
		// remove jump if equal
		PatchMemoryNop(0xBDB01E, 6);
	}
	else {
		// replace jump if equal with unconditional jump
		WriteRelJump(0xBDB01E, 0xBDB17B);
	}
}

void patchMinigameAndScopesUltrawideSupport()
{
	// adjust the fov to zoom the camera out for the menus
	SafeWrite32(0x65A5D5, UInt32(&g_fUltrawideMenuFOVScale)); // LockPickMenu
	SafeWrite32(0x6757BE, UInt32(&g_fUltrawideMenuFOVScale)); // SpecialBookMenu
	SafeWrite32(0x648086, UInt32(&g_fUltrawideMenuFOVScale)); // HUDMainMenu (scopes)
	SafeWrite32(0x69D04D, UInt32(&g_fUltrawideMenuFOVScale)); // FORenderedMenuRaceSex
	SafeWrite32(0x69DE3C, UInt32(&g_fUltrawideMenuFOVScale)); // FORenderedTerminal

	// remove division by 2 for screen height and width when applying the fade to black fader
	SafeWriteBuf(0x6182A2, "\x90\x90\x90\x90\x90\x90\x8B\xD8\x90\x90\x90\x90\xD9\x5C\x24\x58\xDB\x05", 18);
}

void patchTextureMemoryAllocator()
{
	if (*(UInt32*)0x87BEC5 != 0x003A49AB)
	{
		// something has already patched the call address, so do nothing
		return;
	}

	if (HMODULE d3d9 = GetModuleHandleA("d3dx9_38.dll"))
	{
		if (D3DXCreateTextureFromFileInMemoryEx = (D3DXCreateTextureFromFileInMemoryEx_)GetProcAddress(d3d9, "D3DXCreateTextureFromFileInMemoryEx"))
		{
			// replaces a call with D3DPOOL_MANAGED with D3DPOOL_DEFAULT to prevent textures being mirrored in RAM
			WriteRelCall(0x87BEC4, (UInt32)CreateTextureHook);
		}
	}
}

void patchLazyInitMapMenu()
{
	// prevent recalculating quest menu if it's already populated and a quest update hasn't occurred
	WriteRelJump(0x6672C4, UInt32(SetupMapMenuQuestPane));
	WriteRelCall(0x648721, UInt32(QuestUpdateHook));
	WriteRelCall(0x547863, UInt32(QuestUpdateHook2));

	// prevent recalculating note menu if no new notes have been added or removed
	WriteRelCall(0x6672DB, UInt32(SetupMapMenuNotesPane));
	WriteRelCall(0x780FDE, UInt32(NoteAddedHook));
	WriteRelCall(0x781058, UInt32(NoteRemovedHook));
}

void patchUseBookMenuForNotes()
{
	WriteRelCall(0x6678BC, UInt32(MapMenuSetNoteSelectedHook));
	WriteRelCall(0x6678D4, UInt32(MapMenuClickNoteHook));

	// remove IsControllerConnected check
	SafeWrite8(0x66783A, 0xEB);
}

void patchLockpickContainer()
{
	SafeWrite16(0x65CB76, 0x1BEB); // skip TESObjectREFR__Activate, and skip setting a byte that prevents the LevelUpMenu showing till a container is opened

	// remove call to TESObjectREFR__Activate when using keys on containers
	NopFunctionCall(0x4B7740, 4);
}

void patchSortNotes()
{
	WriteRelCall(0x667C77, UInt32(FormSorting::SetNoteVisibilityHook));
	WriteRelCall(0x6640DD, UInt32(FormSorting::SetNoteVisibilityHook));
}

void patchSortQuests()
{
	auto SortingFunction = FormSorting::CompareAlphabetically;
	switch (g_iQuestSortingMode)
	{
	case FormSorting::kTileAlpha:
		SortingFunction = FormSorting::CompareAlpha;
		break;
	case FormSorting::kAlphabeticalAndTileAlpha:
		SortingFunction = FormSorting::CompareAlphabeticallyAndAlpha;
		break;
	}
	SafeWrite32(0x6650C2, UInt32(SortingFunction));
}

void patchNoUseBookIfSkillLevel100()
{
	// since skill cap should be 100, not 200
	// replaces	cmp eax, 200 
	// with		cmp eax, 100 and a message if >= 100
	WriteRelJump(0x4B6369, UInt32(BookUseCheckLevelHook));
}

void patchScrollingDoesntZoomIfPOVIsntHeld()
{
	// check whether the POV key is held before allowing mousewheel to change camera height
	WriteRelCall(0x77C2B9, UInt32(MousewheelChangeCameraHeightHook));
}

void patchInventoryCompareWeaponDamage()
{
	WriteRelCall(0x61BE1B, UInt32(InventoryCompareWeaponStats));
}

void patchInventoryCompareArmorStats()
{
	WriteRelCall(0x61C029, UInt32(InventoryCompareArmorStatsHook));

	// replace add esp, 0x14 with add esp, 0x4 because cdecl->fastcall
	SafeWrite8(0x61C030, 0x4);
}

void patchVATSExitKey()
{
	// Add a hook before the control states are reset for VATS to store whether MenuMode is pressed
	WriteRelJump(0x6E44D2, UInt32(PreVATSStoreMenuModeState));
}

void patchHUDRegionLocationNameDisplay()
{
	WriteRelCall(0x782AEB, UInt32(HUDMainMenuSetRegionLocationTextHook));

	if (g_bRegionNamesUpdateNearMapMarkers) WriteRelCall(0x64C343, UInt32(IsMarkerVisibleWrapper));
	PCFunctionCallbacks.push_back(&RegionLocationTrySetTextCallback);
}

void fixInventoryNullSelectionCrash()
{
	WriteRelJump(0x6542B9, UInt32(InventoryNullSelectionCrashFix));
}

void patchCookableGrenades()
{
	WriteRelJump(0x7CDC77, UInt32(CreateProjectileSetDetonationTimeHook));

	if (g_bDisableGrenadeDistanceIncrease)
	{
		WriteRelJump(0x7CA06E, UInt32(ThrowGrenadeShouldScaleDistanceHook));
	}

	if (g_bOvercookedGrenadesExplode || g_bCookableGrenadesPlaySound)
	{
		WriteRelJump(0x77CED1, UInt32(IncreaseGrenadeTimerHook));
	}
}

void patchLouderThirdPersonEmptyClipSound()
{
	// use the first person sound for empty clip
	SafeWrite8(0x706D11, 0xEB);
}

void patchLevelUpMenuScrollwheel()
{
	SafeWrite32(0xE0611C, UInt32(LevelUpMenuMousewheel));
}

void patchContinueHolotapeWhenViewingOtherNotes()
{
	// don't stop the current holotape if the new note is not voice/sound
	WriteRelJump(0x6678E2, UInt32(OnStopHolotapeHook));
}

char* __fastcall GetNPCNamePrompt(TESObjectREFR* ref)
{
	bool hasSpokenToPC = ref->HasTalkedToPC();
	char* promptStr = (char*)0x1076628;

	PromptType type = ThisCall<PromptType>(0x4EF470, ref);

	// don't modify the string if it isn't an npc that can be spoken to or stolen from
	if (type == kTalk || type == kTake)
	{
		if (g_bUnspokenNPCIndicator)
		{
			if (!hasSpokenToPC)
			{
				strcat(promptStr, "*");
			}
		}
		else
		{
			if (!(hasSpokenToPC || g_bShowNameOnDeadNPCs && ref->IsDying(true)))
			{
				*promptStr = '\0';
			}
		}
	}
	return promptStr;
}

_declspec(naked) void NPCNamePromptHook()
{
	static const UInt32 retnAddr = 0x64AE5A;
	_asm
	{
		// check if the NPC has the "spoken to" flag
		push ecx

		mov ecx, esi
		call GetNPCNamePrompt
		pop ecx

		push eax
		jmp retnAddr
	}
}

void hideNPCNamesIfNotSpokenTo()
{
	WriteRelJump(0x64AD6F, UInt32(NPCNamePromptHook));
}

void patchUnDiscoveredLocationVisibilityHUD()
{
	WriteRelJump(0x64C579, UInt32(HUDCheckIsMarkerVisible));
}

void addSaveLoadHandlers()
{
	WriteRelCall(0x6D102A, UInt32(OnLoadGame));
	WriteRelCall(0x6CEB89, UInt32(OnSaveGame));
}

void patchIgnoreCompanionsVATS()
{
	WriteRelJump(0x693BCA, UInt32(hookCompanionVats));
}

void removeLTRTOnPipboyWhenControllerIsConnected()
{
	SafeWrite8(0x478DB0, 0xEB);
}

void fixNullWorldspaceCrash()
{
	WriteRelJump(0x6D37EC, UInt32(RefGetWorldspaceHook));
}

void patchFixSemiAutoFireQueueing()
{
	WriteRelJump(0x77CBCE, UInt32(ShouldQueueAttackHook));
	WriteRelJump(0x707225, UInt32(ShouldPreventFireAnimHook));
}

void addInitGamesettingsHandler()
{
	WriteRelCall(0x446DB7, UInt32(InitGameSettings));
}

void patchShowMissingMasterNames()
{
	// print out the missing masters for a file if they are found (and immediately stop execution)
	WriteRelCall(0x446451, UInt32(OnMissingMastersHook));
}

void patchLocationalMeleeDamage()
{
	SafeWrite16(0x7C3E93, 0x11EB);
}

void patchNoCharacterNameLimit()
{
	SafeWrite16(0x68CD2D, 0x25EB);
}

void patchLockpickRememberBobbyPinAngle()
{
	SafeWrite16(0x65D064, 0xEED9); // fldz
	WriteRelJump(0x65D064 + 2, 0x65D0E0);
}