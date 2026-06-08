#pragma once
#define MAX_HEAP_INITAL_ALLOC 768

#define directInputAddr 0x11795C4
#define isHeldOffset 0x18F8
/* DirectX Scancodes */
#define LCTRL 29 + isHeldOffset
#define LSHIFT 42 + isHeldOffset
#define RCTRL 157 + isHeldOffset
#define RSHIFT 54 + isHeldOffset
#define LALT 56 + isHeldOffset

#include <time.h>
#include "fose\PluginAPI.h"
#include "fose_common\SafeWrite.h"
#include "fose\GameAPI.h"
#include "fose\GameInterface.h"
#include "fose\GameObjects.h"
#include "fose/ParamInfos.h"
#include "fose/GameExtraData.h"
#include "fose/GameSettings.h"
#include <string>
#include <fstream>
#include <algorithm>
#include <regex>
#include <list>
#include "settings.h"
#include "fose/GameData.h"

bool versionCheck(const FOSEInterface* fose);
TimeGlobal* timeGlobals = (TimeGlobal*)0x1090BA0;
float* fAnimTimePassed = (float*)0x107A0F8;
NiNode** g_niCamera1stNode = (NiNode**)0x107BA78;
AnimGroupInfo* animInfos = (AnimGroupInfo*)0xF5ACA0;

HMODULE StewieTweakHandle;
DebugLog s_log;

PlayerCharacter* g_thePlayer = NULL;
DataHandler* g_dataHandler;
void patchIncludeOffsetInNVACLogs();
void writePatches();
int __fastcall OpenStartMenuIfNotPaused(OSInputGlobals* inputGlobals, void* edx, ControlCode key, KeyState state);

int lastSaveTime = 0;
int consoleOpenTime;
int startMenuOpenTime;

bool shouldRefreshQuestMenu;
bool shouldRefreshNoteMenu;
TESQuest* lastQuest;

void MessageHandler(FOSEMessagingInterface::Message* msg)
{
	switch (msg->type)
	{
	case FOSEMessagingInterface::kMessage_PostLoad:
	{
		if (g_bDescriptiveNVACLog) patchIncludeOffsetInNVACLogs();
		break;
	}
	case FOSEMessagingInterface::kMessage_PostLoadGame:
		// unimplemented!
		break;
	case FOSEMessagingInterface::kMessage_SaveGame:
		// unimplemented!
		break;
	}
}

void __fastcall OnSaveGame(void* a1, void* edx, void* a2)
{
	lastSaveTime = timeGlobals->msPassed;

	ThisCall(0x6D2C00, a1, a2);
}

void __cdecl OnLoadGame(void* a1, void* a2)
{
	CdeclCall(0x6D2370, a1, a2);

	*(UInt32*)0x107BA5C = 0; // fix vanilla bug where 'is attack queued' (e.g. when spam firing a semi-auto weapon) wasn't reset upon loading a save

	lastSaveTime = timeGlobals->msPassed;
	consoleOpenTime = lastSaveTime;
	startMenuOpenTime = lastSaveTime;

	shouldRefreshQuestMenu = true;
	shouldRefreshNoteMenu = true;
	lastQuest = nullptr;

	if (g_bPauseOnSaveLoad)
	{
		WriteRelCall(0x628D41, UInt32(OpenStartMenuIfNotPaused));
	}
}

void deleteFirstNLines(char* filename, unsigned int lineCount = 50)
{
	std::ifstream infile(filename, std::ios::in);
	if (infile.is_open())
	{
		std::string line;
		std::list<std::string> filelines;
		while (infile)
		{
			getline(infile, line);
			filelines.push_back(line);
		}
		infile.close();
		std::list<std::string>::iterator deletebegin = filelines.begin(), deleteend;
		deleteend = deletebegin;
		for (int i = 0; i < lineCount; i++)
			deleteend++;
		filelines.erase(deletebegin, deleteend);

		std::ofstream outfile(filename, std::ios::out | std::ios::trunc);
		if (outfile.is_open())
		{
			for (std::list<std::string>::const_iterator sli = filelines.begin();
				sli != filelines.end(); sli++)
				outfile << *sli << "\n";
		}
		outfile.close();
	}
}

unsigned int GetLineCount(char* fileName)
{
	std::ifstream inputFile(fileName);

	// new lines will be skipped unless we stop it from happening:    
	inputFile.unsetf(std::ios_base::skipws);

	// count the newlines with an algorithm specialized for counting:
	return std::count(
		std::istream_iterator<char>(inputFile),
		std::istream_iterator<char>(),
		'\n');
}

void removeChar(char* str, const char garbage)
{
	char* src, * dst;
	for (src = dst = str; *src != '\0'; src++)
	{
		*dst = *src;
		if (*dst != garbage) dst++;
	}
	*dst = '\0';
}

#define STRINGS_EQUAL 0
bool __fastcall IsConsoleStringEqualToLastSent(void* ecx, char** str)
{
	ConsoleManager* mgr = ConsoleManager::GetSingleton();
	ConsoleManager::TextNode* lastSent = mgr->inputHistory.first->next;
	if (!lastSent || !lastSent->text.m_dataLen || lastSent->text.m_dataLen >= MAX_PATH) return false;

	char sanitisedInput[MAX_PATH];
	strcpy(sanitisedInput, lastSent->text.m_data);
	removeChar(sanitisedInput, '|');

	return stricmp(sanitisedInput, *str) == STRINGS_EQUAL;
}

_declspec(naked) void ConsoleSendHook2()
{
	static const UInt32 skipAddr = 0x62B8AD;
	static const UInt32 retnAddr = 0x62B87F;
	_asm
	{
		lea edx, dword ptr ss : [esp + 0x24]
		lea ecx, dword ptr ds : [esi + 0x8]
		pushad
		call IsConsoleStringEqualToLastSent
		test al, al
		jne skip

		popad
		jmp retnAddr

		skip :
		popad

			push edx
			mov eax, 0x004A8CE0 // String::ClearAndSet
			mov[esi + 4], ebp
			call eax

			push ebp // 0
			jmp skipAddr
	}
}

void DeferredInit();

void DeferredInitInjector()
{
	static byte callCounter = 0;

	if (callCounter > 0)
	{
		DeferredInit();
		// remove this hook, restoring the original code
		SafeWriteBuf(0x6EED1A, "\x8B\x0D\xD4\xA0\x07\x01", 6);
	}
	callCounter++;
	_asm
	{mov ecx, dword ptr ds : [0x107A0D4] }
}

bool IsShiftHeld()
{
	return GetAsyncKeyState(VK_SHIFT) < 0;
	/*
	_asm
{
		mov ecx, dword ptr ds : [directInputAddr]
		cmp     byte ptr[ecx + LSHIFT], 0
		jne		done
		cmp     byte ptr[ecx + RSHIFT], 0

	done:
		setne al
		ret
	}
	*/
}

enum ActorValueCode
{
	kAVCode_ActionPoints = 12,
	kAVCode_CarryWeight = 0xD,
	kAVCode_InventoryWeight = 0x2E,
};

bool __stdcall isPlayerInDanger()
{
	return g_thePlayer->pcInCombat && !g_thePlayer->pcUnseen;
}

int lastCombatTime = 0;
void _declspec(naked) ShowXPHook()
{
	static const UInt32 retnAddr = 0x648A50;
	static const UInt32 dontShowXPAddr = 0x648F35;
	_asm
	{
		jnz dontShowXP

		call isPlayerInDanger
		test al, al
		mov eax, dword ptr ds : [0x1090BB0] // timeGlobals->msPassed
		je playerNotInDanger
		mov lastCombatTime, eax
		jmp dontShowXPAddr

	playerNotInDanger :
		sub eax, lastCombatTime
		cmp eax, 3000
		jae showXP

	dontShowXP :
		jmp dontShowXPAddr

	showXP :
		jmp retnAddr
	}
}

_declspec(naked) void CheckNumpadKeys()
{
	static const UInt32 originalChecks = 0x620B32;
	static const UInt32 leaveFunction = 0x620B40;
	_asm
	{
	originalcode:
		jne checkNum0
			pop ebp
			mov edi, 0x80000005
			jmp leaveFunction

			checkNum0 :
		cmp ebp, 82
			jne checkNum1
			pop ebp
			mov edi, 48
			jmp leaveFunction

			checkNum1 :
		cmp ebp, 79
			jne checkNum2
			pop ebp
			mov edi, 49
			jmp leaveFunction

			checkNum2 :
		cmp ebp, 80
			jne checkNum3
			pop ebp
			mov edi, 50
			jmp leaveFunction

			checkNum3 :
		cmp ebp, 81
			jne checkNum4
			pop ebp
			mov edi, 51
			jmp leaveFunction

			checkNum4 :
		cmp ebp, 75
			jne checkNum5
			pop ebp
			mov edi, 52
			jmp leaveFunction

			checkNum5 :
		cmp ebp, 76
			jne checkNum6
			pop ebp
			mov edi, 53
			jmp leaveFunction

			checkNum6 :
		cmp ebp, 77
			jne checkNum7
			pop ebp
			mov edi, 54
			jmp leaveFunction

			checkNum7 :
		cmp ebp, 71
			jne checkNum8
			pop ebp
			mov edi, 55
			jmp leaveFunction

			checkNum8 :
		cmp ebp, 72
			jne checkNum9
			pop ebp
			mov edi, 56
			jmp leaveFunction

			checkNum9 :
		cmp ebp, 73
			jne checkNumMinus
			pop ebp
			mov edi, 57
			jmp leaveFunction

			checkNumMinus :
		cmp ebp, 74
			jne checkNumPlus
			pop ebp
			mov edi, 45
			jmp leaveFunction

			checkNumPlus :
		cmp ebp, 78
			jne checkNumDot
			pop ebp
			mov edi, 43
			jmp leaveFunction

			checkNumDot :
		cmp ebp, 83
			jne checkNumSlash
			pop ebp
			mov edi, 46
			jmp leaveFunction

			checkNumSlash :
		cmp ebp, 181
			jne checkNumStar
			pop ebp
			mov edi, 47
			jmp leaveFunction

			checkNumStar :
		cmp ebp, 55
			jne checkNumEnter
			pop ebp
			mov edi, 42
			jmp leaveFunction

			checkNumEnter :
		cmp ebp, 156
			jne checkOriginal
			pop ebp
			mov edi, 0x80000008
			jmp leaveFunction

			checkOriginal :
		jmp originalChecks

	}
}

_declspec(naked) void checkSittingSleepWaitHook()
{
	static const UInt32 waitAddr = 0x78A087;
	static const UInt32 skipAddr = 0x78A0B9;
	_asm
	{
		cmp byte ptr ds : [0x107BA65] , 1 // isGodMode
		je createSleepWaitMenu

		/* get player's sitting state */
		mov ecx, dword ptr ds : [0x107A104]
		mov edx, [ecx]
		mov eax, [edx + 0x214]
		call eax

		cmp eax, 4 /* 4 -> sat down */
		jne dontCreateMenu

		createSleepWaitMenu :
		mov ecx, 0x107C0A0
		jmp waitAddr

	dontCreateMenu :
	}
	QueueUIMessage("You cannot wait while standing!", neutral, NULL, NULL, 1.0F);
	_asm
	{jmp skipAddr}
}

bool IsGodmodeEnabled()
{
	return *(UInt8*)0x107BA65;
}

bool __stdcall jumpingTryDecreaseAP()
{
	if (g_thePlayer->GetMovementFlags() & kSwimming) return true;
	if (IsGodmodeEnabled()) return true;

	/* don't decrease AP if jump within 300ms of another jump*/
	static int lastJumpTime = 0;
	int currentTime = timeGlobals->msPassed;
	if (currentTime < lastJumpTime + 300) {
		return true;
	}

	float pcActionPoints = g_thePlayer->avOwner.Fn_02(kAVCode_ActionPoints);

	if (g_bJumpWithoutEnoughAP)
	{
		int jumpCost = (pcActionPoints > g_iJumpAPCost) ? g_iJumpAPCost : pcActionPoints;
		g_thePlayer->DamageActionPoints(jumpCost);
		lastJumpTime = currentTime;
		return true;
	}

	if (pcActionPoints >= g_iJumpAPCost)
	{
		g_thePlayer->DamageActionPoints(g_iJumpAPCost);
		lastJumpTime = currentTime;
		return true;
	}
	return false;
}

_declspec(naked) void hookJumpCheckAP()
{
	static const UInt32 retnAddr = 0x789E9D;
	_asm
	{
		call	jumpingTryDecreaseAP
		test	al, al
		je		dontJump
		mov     edx, [ebx]
		mov     eax, [edx + 0x254]
		mov     ecx, ebx
		call    eax

		dontJump :
		jmp retnAddr
	}
}

_declspec(naked) void SleepWaitHook()
{
	static const UInt32 retnAddr = 0x674A1E;

	_asm
	{
		fst dword ptr ds : [esi + 0x40]
		fld g_fWaitTime
		jmp retnAddr
	}
}

_declspec(naked) void hookQttContainer()
{
	static const UInt32 retnAddr = 0x63BD85;
	static const UInt32 doMoveAddr = 0x63BE0C;
	_asm
	{
		mov ecx, dword ptr ds : [directInputAddr]
		cmp     byte ptr[ecx + LCTRL], 0
		jnz		dropOne
		cmp     byte ptr[ecx + RCTRL], 0
		jnz		dropOne
		cmp     byte ptr[ecx + LSHIFT], 0
		jnz		dropAll
		cmp     byte ptr[ecx + RSHIFT], 0
		jnz		dropAll
		originalcode :
		mov ecx, 0xF636D4
			jmp retnAddr

			dropOne :
		push 1
			jmp doMoveAddr

			dropAll :
		mov ecx, dword ptr DS : [0x10760A8]
			mov eax, dword ptr[ecx + 4]
			push eax
			jmp doMoveAddr

	}
}

_declspec(naked) void hookQttInventory()
{
	static const UInt32 retnAddr = 0x654C5C;
	static const UInt32 doMoveAddr = 0x654C94;
	_asm
	{
		mov ecx, dword ptr ds : [directInputAddr]
		cmp     byte ptr[ecx + LCTRL], 0
		jnz		dropOne
		cmp     byte ptr[ecx + RCTRL], 0    // check left control
		jnz		dropOne
		cmp     byte ptr[ecx + LSHIFT], 0    // check left control
		jnz		dropAll
		cmp     byte ptr[ecx + RSHIFT], 0    // check left control
		jnz		dropAll
		originalCode :
		mov ecx, 0xF636D4
			jmp retnAddr

			dropOne :
		push 1
			jmp doMoveAddr

			dropAll :
		mov ecx, dword ptr DS : [0x1076864]
			mov esi, dword ptr[ecx + 4]
			push esi
			jmp doMoveAddr
	}
}

_declspec(naked) void hookQttBarter()
{
	static const UInt32 retnAddr = 0x634BDE;
	static const UInt32 doMoveAddr = 0x634C1B;
	_asm
	{
		mov		ecx, dword ptr ds : [directInputAddr]
		cmp     byte ptr[ecx + LCTRL], 0
		jnz		dropOne
		cmp     byte ptr[ecx + RCTRL], 0    // check left control
		jnz		dropOne
		cmp     byte ptr[ecx + LSHIFT], 0    // check left control
		jnz		dropAll
		cmp     byte ptr[ecx + RSHIFT], 0    // check left control
		jnz		dropAll
	originalCode :
		mov		ecx, 0xF636D4
		jmp		retnAddr

	dropOne :
		push	1
		jmp		doMoveAddr

	dropAll :
		push	edi
		jmp		doMoveAddr
	}
}

int __fastcall DummyInputGlobalsReturnFalse(OSInputGlobals* input, void* edx, ControlCode code, KeyState state)
{
	return false;
}

UInt8 FramesToResetAttackCheck = 0;
void ResetPreventFireCallback()
{
	if (FramesToResetAttackCheck >= 1)
	{
		if (FramesToResetAttackCheck == 1)
		{
			WriteRelCall(0x77CE60, 0xBE97A0);
			WriteRelCall(0x77D443, 0xBE97A0);
		}
		FramesToResetAttackCheck--;
	}
}

void PreventNextFrameFiringAnim()
{
	// prevent emptied automatic weapons continually firing when the clip runs out by replacing the checks for whether the mouse is held for 3 frames
	WriteRelCall(0x77CE60, UInt32(DummyInputGlobalsReturnFalse));
	WriteRelCall(0x77D443, UInt32(DummyInputGlobalsReturnFalse));
	FramesToResetAttackCheck = 3;
	*(char*)0x107BA59 = 1;
	*(UInt32*)0x107BA5C = 0;
}

void PlayNoAmmoSound(PlayerCharacter* pc, TESObjectWEAP* weap)
{
	TESSound* noAmmoSound = weap->sounds[3];
	if (!noAmmoSound) return;

	ExtraSound* extraSound = (ExtraSound*)pc->extraDataList.GetByType(kExtraData_Sound);
	if (!(extraSound && ThisCall<bool>(0xBD0390, &extraSound->sound)))
	{
		bool isThirdPersonSound = pc->isThirdPerson && !g_bUseFirstPersonEmptyClipSound;
		UInt32 flags = isThirdPersonSound ? 0x102 : 0x200101;
		const char* filename = noAmmoSound->soundFile.path.CStr();

		Sound toPlay;
		StdCall<Sound*>(0xBCFC40, &toPlay, filename, flags, noAmmoSound);

		if (isThirdPersonSound)
		{
			ThisCall(0xBD0290, &toPlay, pc->posX, pc->posY, pc->posZ);
		}

		toPlay.Play();

		// ExtraDataList__UpdateExtraSound
		ThisCall(0x410890, &pc->extraDataList, &toPlay);
	}
}

bool __fastcall ManualReloadShouldAutoReload(PlayerCharacter* pc, TESObjectWEAP* weap)
{
	if (IsVATSKillCamActive()) return true;


	// weapon info will be NULL if the equipped weapon was a throwable
	if (!weap) return true;

	// automatically reload weapons whose clip is less than or equal to a threshold
	if (g_iManualReloadClipSizeThreshold && (g_iManualReloadClipSizeThreshold >= weap->clipRounds.clipRounds))
	{
		return true;
	}

	if (weap->IsAutomatic())
	{
		if (g_bManualReloadPreventAutoFiringAnim) PreventNextFrameFiringAnim();
		if (g_bManualReloadPlayNoAmmoSound) PlayNoAmmoSound(pc, weap);
	}

	return false;
}

_declspec(naked) void __fastcall HookAmmoCall()
{
	static const UInt32 bypassReloadAddr = 0x715AE7;
	static const UInt32 reloadAddr = 0x715A4B;
	_asm
	{
		// still have result of cmp in register, so will jump if ammo count not equal to 0 
		jnz dontReload
	isPlayerCheck:
		cmp esi, g_thePlayer
		jne reload
	vatsCheck:
		mov ecx, esi // actor
		mov edx, ebx // weapon
		call ManualReloadShouldAutoReload
		test al, al
		jne reload
	dontReload:
		jmp bypassReloadAddr
	reload :
		jmp reloadAddr
	}
}

bool playerInDanger()
{
	return g_thePlayer->pcInCombat && !g_thePlayer->pcUnseen;
}

bool __stdcall pipboyTryDecreaseAP()
{
	float pcActionPoints = g_thePlayer->avOwner.Fn_02(kAVCode_ActionPoints);

	if (pcActionPoints >= g_iPipboyAPCost)
	{
		g_thePlayer->DamageActionPoints(g_iPipboyAPCost);
		return true;
	}
	return false;
}

void __fastcall TryOpenPipboyHook(InterfaceManager* im, void* edx, void (*callback)(void), signed int menuCode)
{
	if (playerInDanger() && !IsGodmodeEnabled() && !(g_bPipboyUseActionPoints && pipboyTryDecreaseAP()))
	{
		if (g_bPipBoyCombatShowMessage)
		{
			if (g_bPipboyUseActionPoints) QueueUIMessage("Not enough AP to use pipboy in combat!", pain, nullptr, nullptr, 1.0F);
			else QueueUIMessage("You cannot use your PipBoy in combat!", pain, nullptr, nullptr, 1.0F);
		}
	}
	else
	{
		// TryOpenPipBoy
		ThisCall(0x61F780, im, callback, menuCode);
	}
}

bool __stdcall overEncumberedJumpingTryDecreaseAP()
{
	if (IsGodmodeEnabled()) return true;
	if (g_thePlayer->GetMovementFlags() & kSwimming) return true;
	
	/* don't decrease AP if jump within 300ms of another jump*/
	static int lastJumpTime = 0;
	if (timeGlobals->msPassed < lastJumpTime + 300) {
		return true;
	}

	float pcActionPoints = g_thePlayer->avOwner.Fn_02(kAVCode_ActionPoints);

	int jumpCost = (pcActionPoints > g_iEncumberedJumpAPCost) ? g_iEncumberedJumpAPCost : pcActionPoints;
	g_thePlayer->DamageActionPoints(jumpCost);

	lastJumpTime = timeGlobals->msPassed;
	return true;
}

_declspec(naked) void overEncumberedJumpHook()
{
	static const UInt32 retnAddr = 0x789E9D;
	static const UInt32 jumpAddr = 0x789E77;
	_asm
	{

		mov     edx, [ebx]
		mov     eax, [edx + 0x358]
		mov     ecx, ebx
		call    eax

		test    al, al
		jne overEncumbered
		mov     eax, [ebx]
		mov     edx, [eax + 0x254]
		jmp jumpAddr

	overEncumbered:
		call overEncumberedJumpingTryDecreaseAP
		test al, al
		je dontJump

		jump :
		mov     edx, [ebx]
		mov     eax, [edx + 0x254]
		mov     ecx, ebx
		call    eax

	dontJump :
		jmp retnAddr
	}
}

int lastEncumberedTime = 0; // ms
bool __stdcall overencumberedTryDecreaseAP()
{
	float pcActionPoints = g_thePlayer->avOwner.Fn_02(kAVCode_ActionPoints);
	if (pcActionPoints >= g_iEncumberedAPDrain)
	{
		_asm
		{
			mov eax, dword ptr ds : [0x1090BB0] // timeGlobals->msPassed
			mov ecx, eax
			sub eax, lastEncumberedTime
			cmp eax, g_iEncumberedAPDrainMS

			jl dontDamage
			mov lastEncumberedTime, ecx
		}
		g_thePlayer->DamageActionPoints(g_iEncumberedAPDrain);

		_asm
		{
		dontDamage:
			cmp eax, 0
			jl walk
		}
		return true;
	}
	/* if player does not have enough AP, don't let them try and run for the next 8 seconds (to recharge AP) */
	_asm
	{
		mov eax, dword ptr ds : [0x1090BB0] // timeGlobals->msPassed
		add eax, 8000
		mov lastEncumberedTime, eax
		walk :
	}
	return false;
}

int lastMovementFlags = 0;
_declspec(naked) void onSetMovementFlagsHook()
{
	static const UInt32 retnAddr = 0x789A66;
	_asm
	{
		mov lastMovementFlags, esi
		cmp dword ptr ds : [0x108D0A0] , 4
		jmp retnAddr
	}
}

_declspec(naked) void overEncumberedMovementHook()
{
	static const UInt32 noSlowAddr = 0x7897FC;
	static const UInt32 slowAddr = 0x78987A;
	_asm
	{
		mov eax, dword ptr ds : [ebx]
		mov edx, dword ptr ds : [eax + 0x358]
		mov ecx, ebx
		call edx
		test al, al
		je dontSlow

		/* check if the player is moving before lowering AP */

		mov cx, word ptr ds : [lastMovementFlags]
		and cl, 0x0F
		mov lastMovementFlags, 0
		je slow

		call overencumberedTryDecreaseAP
		test al, al
		jne dontSlow

	slow :
		jmp slowAddr

	dontSlow :
		jmp noSlowAddr
	}
}

_declspec(naked) void ammoCheckGodMode()
{
	static const UInt32 shootAddr = 0x706AFA;
	static const UInt32 noEquippedAmmoAddr = 0x706C94;
	static const UInt32 hasEquippedAmmoAddr = 0x706AE2;

	_asm
	{
		// check if actor is equal to the player
		cmp esi, dword ptr ds : [0x107A104]
		jne skipGodmodeCheck

		cmp byte ptr ds : [0x107BA65] , 1 // isGodMode
		je shoot

	skipGodmodeCheck:
		test eax, eax
		je dontShoot
		jmp hasEquippedAmmoAddr

	dontShoot :
		jmp noEquippedAmmoAddr

	shoot:
		jmp shootAddr
	}
}

_declspec(naked) void lockpickInputHook()
{
	static const UInt32 IsDXKeyPressed = 0xBE97A0;
	_asm
	{
		test eax, eax
		jnz rotate

		push esi
		push 4
		mov ecx, dword ptr ds : [directInputAddr]
		call IsDXKeyPressed
		test eax, eax
		jnz rotate

		pop esi
		retn 4

	rotate:
		mov eax, 1
		pop esi
		retn 4
	}
}

_declspec(naked) void PlayerCollisionHook()
{
	static const UInt32 collisionAddr = 0x78A127;
	static const UInt32 noCollisionAddr = 0x78A131;
	_asm
	{
		jnz noCollision
		mov ecx, dword ptr ds : [directInputAddr]
		add ecx, dword ptr ds : [g_iDisableCollisionKey]
		cmp byte ptr[ecx], 0
		jnz	noCollision

		push 0
		mov ecx, ebx
		jmp collisionAddr

		noCollision :
		jmp noCollisionAddr

	}
}

_declspec(naked) void DeathCamHook()
{
	static const UInt32 continueDeathcam = 0x78B2B9;
	static const UInt32 endDeathCam = 0x78B217;
	_asm
	{
		fnstsw ax
		test ah, 0x41
		je endCam
		mov ecx, dword ptr ds : [directInputAddr]
		cmp     byte ptr[ecx + LALT], 0
		jne		endCam

		jmp continueDeathcam

		endCam :
		jmp endDeathCam

	}
}

const char* AboveTexturePath = "Interface\\HUD\\glow_hud_tick_mark_above.dds";
const char* BelowTexturePath = "Interface\\HUD\\glow_hud_tick_mark_below.dds";

_declspec(naked) void CompassUIPathHook()
{
	static const UInt32 retnAddr = 0x64CE3C;
	_asm
	{
		fild dword ptr ds : [g_iCompassHeight]
		fld dword ptr[esp + 0x48]
		fcom
		fnstsw ax
		test ah, 0x5
		jp above

		fchs
		fcompp
		fnstsw ax
		test ah, 0x41
		je below

		originalCode :
		push 0xE05760
			jmp retnAddr

			above :
		fstp ST(1)
			fstp ST(0)
			push AboveTexturePath
			jmp retnAddr

			below :
		push BelowTexturePath
			jmp retnAddr
	}
}

/* gets the last time a cell was visited, 0 if unvisited */
__declspec(naked) SInt32 __fastcall GetDetachTime(TESObjectCELL* cell)
{
	__asm
	{
		push	kExtraData_DetachTime
		add		ecx, 0x28
		call	BaseExtraList::GetByType
		test	eax, eax
		jz done
		mov eax, [eax + 0xC]
		done:
		retn
	}
}

char* cellIsUnvisitedPrompt = "%s %s %s*";
char* cellIsRespawnedPrompt = "%s %s %s+";
/* returns an alternate prompt if the cell has not been visited before, or was last visited long enough ago for the cell to have respawned */
char* __fastcall GetDoorPromptString(TESObjectREFR** doors)
{
	if (doors && *doors)
	{
		TESObjectCELL* parentCell = (*doors)->parentCell;

		if (parentCell && parentCell->IsInterior())
		{
			int detachTime = GetDetachTime(parentCell);
			if (!detachTime) return cellIsUnvisitedPrompt;
			if (g_bPatchRespawnedCellName)
			{
				int hoursToRespawn = *(int*)0xF4FAB4;
				int gameHoursPassed = ThisCall<int>(0x6E2B00, (UInt32*)0x1079F68); //TESGlobal__GetHoursPassed(g_gameTimeGlobals);

				if ((gameHoursPassed - detachTime) > hoursToRespawn)
					return cellIsRespawnedPrompt;
			}
		}
	}
	return (char*)0xE05748; // vanilla string
}

char* cellNoSeenData = "%s %s %s*";
_declspec(naked) void SetDoorStringHook()
{
	static const UInt32 retnAddr = 0x64ACA9;

	_asm
	{
		mov ecx, ebp
		call GetDoorPromptString
		push eax
		jmp retnAddr
	}
}

_declspec(naked) void ComputerCheckWaitTimeHook()
{
	static const UInt32 retnAddr = 0x641B5F;
	_asm
	{
		add eax, 0x9C4
		cmp eax, [esi + 0x1D0]
		jmp retnAddr
	}
}

_declspec(naked) void PlaceMarkerHook()
{
	static const UInt32 retnAddr = 0x00668315;
	_asm
	{
		mov ecx, dword ptr ds : [0x01075B24] //InterfaceManager
		je noMarker

		mov byte ptr ds : [ecx + 0xE4] , 1 // InterfaceManager->messageBoxResult
		jmp done

		noMarker :
		mov byte ptr ds : [ecx + 0xE4] , 0
			done :
			mov eax, 0x663B00
			call eax
			jmp retnAddr
	}
}

UInt32 bias_tgt;
UInt32 bias_gtc;
void FastExit()
{
	TerminateProcess(GetCurrentProcess(), 0);
}
UInt32 GetTickCountFix()
{
	return (timeGetTime() - bias_tgt);
}

void HookGetTickCount()
{
	if (g_bFastResolution) timeBeginPeriod(1);
	bias_gtc = 0;
	UInt32 t1 = GetTickCount(), t2;
	while (t1 == (t2 = GetTickCount()));
	bias_tgt = timeGetTime() - t2;

	SafeWrite32(0xD9B090, UInt32(&GetTickCountFix));
}

_declspec(naked) void PipboyClockHook()
{
	static const UInt32 retnAddr = 0x667491;
	static const char* formatString = "%s, %d:%02d %s";
	_asm
	{
		cmp esi, 12
		je midDay
		jg afterMidday

		/* AM */
		cmp esi, 0
		jne afterMidnight
		add esi, 12
		afterMidnight:
		mov ecx, dword ptr ds : [0xF64758] // sAMTime
			jmp setHours

			/* PM */
			afterMidday :
		sub esi, 12
			midDay :
			mov ecx, dword ptr ds : [0xF64764] // sPMTime

			setHours :
			push ecx // sAm

			push edi // minutes
			push esi // hour
			push eax // date
			lea ecx, [esp + 0x28]
			push formatString//0xE07708
			jmp retnAddr
	}
}

_declspec(naked) void inputSkipArrowCheckHook()
{
	_asm
	{
		mov ebx, [esp + 0x20]
		mov eax, 0x628C03
		jmp eax
	}
}

_declspec(naked) void inputSoundSkipArrowCheckHook()
{
	_asm
	{
		push 0x628C03 // return address
		mov eax, 0xBD00C0
		jmp eax
	}
}

_declspec(naked) void HookShouldRepeatKey()
{
	_asm
	{
		mov edi, eax
		or al, 0x20	// Change to lower-case
		cmp eax, 'w'
		je isRepeatKey
		cmp eax, 'a'
		je isRepeatKey
		cmp eax, 's'
		je isRepeatKey
		cmp eax, 'd'
		je isRepeatKey
		jmp done

		isRepeatKey :
		push edi
			mov ecx, esi
			mov eax, 0x61E580
			call eax
			done :
		pop ebp
			pop ebx
			mov eax, edi
			pop edi
			pop esi
			ret 8
	}
}

_declspec(naked) void HookEndRepeatingKey()
{
	static const UInt32 pressedAddr = 0x61E672;
	static const UInt32 notPressedAddr = 0x61E5D8;
	_asm
	{
		mov ecx, [esi + 0x150] //interfaceMgr->currentKey
		or cx, 0x20	// Change to lower-case

		mov eax, dword ptr ds : [directInputAddr]
		add eax, isHeldOffset

		cmp ecx, 'w'
		jne checkA
		movsx edx, byte ptr[eax + 17]// inputGlobals->currKeyState[key]
		and edx, 0x80
		je pressed

		checkA :
		cmp ecx, 'a'
			jne checkS
			movsx edx, byte ptr[eax + 30]
			and edx, 0x80
			je pressed

			checkS :
		cmp ecx, 's'
			jne checkD
			movsx edx, byte ptr[eax + 31]
			and edx, 0x80
			je pressed

			checkD :
		cmp ecx, 'd'
			jne notPressed
			movsx edx, byte ptr[eax + 32]
			and edx, 0x80
			je pressed

			notPressed :
		cmp ecx, 0x80000021 //21 instead of 1 because of 'or 0x20' above
			jmp notPressedAddr

			pressed :
		jmp pressedAddr

	}
}

float* s_shapeVerticesZ = NULL;
/*bhkCharControllerShape*/UInt32* s_pcControllerShape = NULL;

__declspec(naked) void InitControllerShapeHook()
{
	static const UInt32 retnAddr = 0x8EF4DA;
	__asm
	{
		mov		eax, 0x10F2EA0

		/* check whether it's the player or their teammates */
		mov		ecx, [ebp]
		cmp		dword ptr[ecx + 4], 0x8F1588 // check previous return address
		jnz		done

		mov		ecx, [ecx]
		cmp		dword ptr[ecx + 4], 0x7695B3 // check 2 return addresses ago
		jnz		done

		mov		ecx, [ecx - 0x10] // MobileObject* this
		cmp		dword ptr[ecx], kVtbl_PlayerCharacter
		jz		proceed
		cmp		byte ptr[ecx + 0x181], 0 //isTeammate
		jz		done

		proceed :
		mov		eax, offset s_pcControllerShape
			cmp		dword ptr[eax], 0
			jnz		done

			// init charControllerShape
			push	0xA0
			call	malloc
			pop		ecx
			mov		s_shapeVerticesZ, eax

			mov		ecx, 0x10F2EA0
			mov		ecx, [ecx]
			mov		ecx, [ecx + 8]
			mov		ecx, [ecx + 0x40]
			mov		dl, 5
			iter1Head:
		movdqu	xmm0, xmmword ptr[ecx + 0x20]
			movdqu	xmmword ptr[eax], xmm0
			mov		dh, 4
			iter2Head :
			movd	xmm0, dword ptr[eax]
			comiss	xmm0, kFltZero
			jb		iter2Next
			subss	xmm0, kFltSix
			iter2Next :
		movd	dword ptr[eax + 0x50], xmm0
			add		eax, 4
			dec		dh
			jnz		iter2Head
			add		ecx, 0x30
			dec		dl
			jnz		iter1Head
			lea		eax, [ebp - 0x154]
			push	dword ptr[edi + 0x2F0]
			push	dword ptr[eax]
			add		eax, 0x1C
			push	eax
			sub		eax, 0x18
			push	eax
			mov		eax, 0x8EC700
			call	eax
			add		esp, 0x10
			push	eax
			mov		ecx, offset s_pcControllerShape
			mov		eax, 0x8E9650 // RefNiRefObject__ReplaceNiRefObject
			call	eax
			done :
		push	eax
			jmp		retnAddr
	}
}

bool s_playerIsSneaking = false;
__declspec(naked) bool __fastcall SneakBoundingBoxFixHook(PlayerCharacter* thePlayer)
{
	__asm
	{
		mov		eax, [ecx + 0x184] // PlayerMover
		test	eax, eax
		jz		done
		mov		eax, [eax + 0x94] // PlayerMover->pcMovementFlags
		and eax, 0xC00
		cmp		eax, 0x400
		setz	al
		cmp		s_playerIsSneaking, al
		jz		done
		mov		ecx, s_pcControllerShape
		test	ecx, ecx
		jz		done
		mov		s_playerIsSneaking, al
		mov		ecx, [ecx + 8]
		mov		ecx, [ecx + 0x40]
		movzx	edx, al
		imul	edx, 0x50
		add		edx, s_shapeVerticesZ
		movdqu	xmm0, xmmword ptr[edx]
		movdqu	xmmword ptr[ecx + 0x20], xmm0
		movdqu	xmm0, xmmword ptr[edx + 0x10]
		movdqu	xmmword ptr[ecx + 0x50], xmm0
		movdqu	xmm0, xmmword ptr[edx + 0x20]
		movdqu	xmmword ptr[ecx + 0x80], xmm0
		movdqu	xmm0, xmmword ptr[edx + 0x30]
		movdqu	xmmword ptr[ecx + 0xB0], xmm0
		movdqu	xmm0, xmmword ptr[edx + 0x40]
		movdqu	xmmword ptr[ecx + 0xE0], xmm0
		done :
		retn
	}
}

_declspec(naked) void SettingsMenuHook()
{
	static const UInt32 retnAddr = 0x680302;
	_asm
	{
		mov ecx, dword ptr ds : [directInputAddr]
		cmp byte ptr[ecx + 11], 0

		je done

		push 0xFF
		push 0
		push ebp
		mov eax, 0xBE8B00
		call eax // SetControlKey(g_inputGlobals, control, keyboardBind, kControlKeyInvalid)

		push 0xA
		mov eax, 0x61E7D0
		call eax // PlayMenuSound(UIPopUpMessageGeneral)
		add esp, 4

		done:
		jmp retnAddr
	}
}

__declspec(naked) void QttMenuEnableWheelHook()
{
	static const UInt32 retnAddr = 0x66AD19;
	static const UInt32 g_interfaceManager = 0x1075B24;
	__asm
	{
		mov esi, ecx

		mov		eax, dword ptr ds : [g_interfaceManager]
		mov eax, [eax]
		fldz
		fcomp	dword ptr[eax + 0x44]
		fnstsw	ax
		test	ah, 0x44
		jnp		done
		test	ah, 1
		setnz	dl
		add		dl, 1
		movzx	eax, dl
		push	0
		push	eax
		mov		eax, [ecx]
		call	dword ptr[eax + 0xC]
		done:
		mov ecx, [esi + 0x34]
			jmp		retnAddr
	}
}

_declspec(naked) void HookArrowKeys()
{
	static const UInt32 checkIsArrowKeyAddr = 0x628BA6;
	static const UInt32 retnAddr = 0x628BF2;
	_asm
	{
		cmp ebx, 'z'
		jb checkWASD
		add ebx, 0x7FFFFFFF
		jmp checkIsArrowKeyAddr

		checkWASD :

		cmp ebx, VK_TAB
			je tab

			cmp  ebx, ' '
			je space
			or bl, 0x20    // Change to lower-case

			cmp ebx, 'a'
			je left

			cmp ebx, 'd'
			je right

			cmp ebx, 'w'
			je up

			cmp ebx, 's'
			je down

			cmp ebx, 'e'
			je entr

			nonSpecialKey :
		xor eax, eax
			jmp retnAddr;

	left:
		mov eax, 0x628BC0
			jmp eax;

	right:
		mov eax, 0x628BDA
			jmp eax;

	down:
		mov eax, 0x2
			jmp retnAddr;

	up:
		xor eax, eax
			inc eax
			jmp retnAddr;

	tab:
		// don't send the special input character if ALT is pressed (for alt-tabbing)
		mov ecx, dword ptr ds : [directInputAddr]
			cmp     byte ptr[ecx + LALT], 0
			jne		nonSpecialKey

			mov eax, 0xA
			jmp retnAddr

			space :
		mov eax, 0x9
			jmp retnAddr

			entr :
		mov eax, 0x628D01
			jmp eax;
	}
}

ExtraTeleport::Data* DoCellColorIcon(Tile* tile, ExtraTeleport::Data* xTeleport)
{
	if (!xTeleport) return xTeleport;

	TESObjectCELL* cell = xTeleport->linkedDoor->parentCell;
	if (!cell) return xTeleport;

	int detachTime = GetDetachTime(cell);

	if (detachTime)
	{
		int hoursToRespawn = *(int*)0xF4FAB4;
		int gameHoursPassed = ThisCall<int>(0x6E2B00, (UInt32*)0x1079F68); //TESGlobal__GetHoursPassed(g_gameTimeGlobals);
		if ((gameHoursPassed - detachTime) > hoursToRespawn)
		{
			/* respawned cell */
			ThisCall(0x617A60, tile, kTileValue_systemcolor, 2);  // Tile__PropagateFloatValue
		}
	}
	else
	{
		/* unvisited cell */
		ThisCall(0x617A60, tile, kTileValue_systemcolor, 0);  // Tile__PropagateFloatValue
	}
	return xTeleport;
}

_declspec(naked) void RenderLocalMapCellIconHook()
{
	static const UInt32 retnAddr = 0x6659D8;
	_asm
	{
	originalCode:
		push eax // ExtraTeleportData
			push esi // Tile
			call DoCellColorIcon
			add esp, 8
			fld dword ptr ds : [0xE068D8]
			jmp retnAddr
	}
}

_declspec(naked) void WeaponDamageHealthHook()
{
	static const UInt32 retnAddr = 0x583A82;
	_asm
	{
		fstp dword ptr ss : [esp + 0x24]

		fld[esp + 0x28] // weapon health
		fcom dword ptr ds : [g_fHealthBufferPercentage]
		fnstsw ax
		test ah, 0x41
		jnp scaleHealth
		fstp ST(0) // pop weapon health
		fld1
		jmp done
		scaleHealth :
		fsubr dword ptr ds : [g_fHealthBufferPercentage]
			fmul dword ptr ds : [g_fHealthBufferScale]
			fld1
			fsubrp ST(1), ST(0)
			done :
			fstp[esp + 0x28]
			fld dword ptr ss : [esp + 0x24]
			jmp retnAddr
	}
}

_declspec(naked) void WeaponDPSHealthHook()
{
	static const UInt32 retnAddr = 0x583CB9;
	_asm
	{
		sub esp, 0x1C
		fld dword ptr ss : [esp + 0x28] // weapon health 

		fcom dword ptr ds : [g_fHealthBufferPercentage]
		fnstsw ax
		test ah, 0x41
		jnp scaleHealth
		fstp ST(0) // pop weapon health
		fld1
		jmp done

		scaleHealth :
		fsubr dword ptr ds : [g_fHealthBufferPercentage]
			fmul dword ptr ds : [g_fHealthBufferScale]
			fld1
			fsubrp ST(1), ST(0)
			done :
			fst dword ptr ss : [esp + 0x28]
			jmp retnAddr
	}
}

_declspec(naked) void AutoSaveHookRequest()
{
	static const UInt32 doSaveAddr = 0x6D6240;
	_asm
	{
		xor eax, eax
		cmp dword ptr ds : [0x10769AC] , eax
		je notInLoadingMenu
		mov[esi + 0xE], 120 // SaveGameManager->AutoSaveTimer = 120
		pop esi
		ret

		notInLoadingMenu :
		jmp doSaveAddr
	}
}

bool GetIsKeyTapped(int key)
{
	return ThisCall<bool>(0xBE8410, *(int**)directInputAddr, key, 1);
}

bool ReloadCurrentSave()
{
	return ThisCall<bool>(0x6D5960, *(void**)(0x10799FC));
}

/* creates a save game, passing NULL as name generate a name based on player location */
bool SaveGame(const char* name)
{
	return ThisCall<bool>(0x6D5EE0, *(void**)0x10799FC, name, -1, 0);
}

/* Autosaves the game, storing autosaves into g_iMaxAutosaveCount slots, doing a fullsave every g_iMaxAutoSaveCount saves */
bool DoIncrementalAutosave()
{
	if (g_iAutoSaveIndex == g_iMaxAutosaveCount)
	{
		g_iAutoSaveIndex = 0;
		if (g_bPeriodicFullsave)
		{
			bool saveSuccess = SaveGame(NULL);
			if (saveSuccess) QueueUIMessage((char*)0xDF8254, happy, NULL, NULL, 1.0F); // saving...
			return saveSuccess;
		}
	}

	g_iAutoSaveIndex++;

	// create file name
	char saveName[MAX_PATH];
	sprintf(saveName, "Autosave - %d", g_iAutoSaveIndex);

	return SaveGame(saveName);
}

bool DoIncrementalSave()
{
	g_iIncrementalSaveIndex %= g_iMaxIncrementalSaveCount;
	g_iIncrementalSaveIndex++;

	// create file name
	char saveName[MAX_PATH];
	sprintf(saveName, "%s - Save %d", GetFullName(g_thePlayer), g_iIncrementalSaveIndex);

	// serialize the save index
	char iniPath[MAX_PATH];
	GetModuleFileNameA(StewieTweakHandle, iniPath, MAX_PATH);
	strcpy_s((char*)(strrchr(iniPath, '\\') + 1), MAX_PATH, INI_NAME);
	char arr[11];
	WritePrivateProfileString("Save Manager", "_iIncrementalSaveIndex", _itoa(g_iIncrementalSaveIndex, arr, 10), iniPath);

	return SaveGame(saveName);
}

bool __fastcall SaveGameManager__DoAutoSave(SaveGameManager* mgr)
{
	mgr->autoSaveTimer = 0;

	if (g_iMinAutosaveIntervalMS > timeGlobals->msPassed - lastSaveTime) return false;

	void* sky = *(*(void***)(0x107A0D8) + 0x1A);
	ThisCall(0x57E0A0, sky, *(float*)(0x107A0F8));
	bool saveSuccess = DoIncrementalAutosave();
	if (saveSuccess)
	{
		// serialize the save index
		char iniPath[MAX_PATH];
		GetModuleFileNameA(StewieTweakHandle, iniPath, MAX_PATH);
		strcpy_s((char*)(strrchr(iniPath, '\\') + 1), MAX_PATH, INI_NAME);
		char arr[11];
		WritePrivateProfileString("Save Manager", "_iAutoSaveIndex", _itoa(g_iAutoSaveIndex, arr, 10), iniPath);
	}
	return saveSuccess;
}

void QueueAutoSave(byte delay)
{
	SaveGameManager* mgr = *(SaveGameManager * *)0x10799FC;
	mgr->autoSaveTimer = delay;
}

/* returns true if the player is alive, not in VATS and in gameMode */
bool __stdcall CanSaveNow()
{
	InterfaceManager* mgr = *(InterfaceManager * *)(0x1075B24);
	return (mgr->currentMode == 1) && ((bool(__stdcall*)(bool noCheckOpenMenus))(0x6D5B50))(false);
}


void ReloadSaveCallback()
{
	if (GetIsKeyTapped(g_iReloadCurrentSaveKey))
	{
		ReloadCurrentSave();
	}
}

void CreateFullSaveCallback()
{
	if (GetIsKeyTapped(g_iCreateSaveKey))
	{
		if (SaveGame(NULL))
		{
			QueueUIMessage((char*)0xDF8254, happy, NULL, NULL, 1.0F); // saving...
			lastSaveTime = timeGlobals->msPassed;
		}
	}
}

void CreateIncrementalSaveCallback()
{
	if (GetIsKeyTapped(g_iIncrementalSaveKey))
	{
		if (DoIncrementalSave())
		{
			QueueUIMessage((char*)0xDF8254, happy, NULL, NULL, 1.0F); // saving...
			lastSaveTime = timeGlobals->msPassed;
		}
	}
}

bool IsMenuModePressed;
void __fastcall PreVATSStoreMenuModeState(OSInputGlobals* inputGlobals)
{
	IsMenuModePressed = inputGlobals->GetControlState(MenuMode, isPressed);
	ThisCall(0xBE9C30, inputGlobals);
}

void ExitVATSCallback()
{
	if (IsVATSKillCamActive())
	{
		bool isRightMouseHeld = GetAsyncKeyState(VK_RBUTTON) < 0;
		if (isRightMouseHeld || IsMenuModePressed)
		{
			// prevent MenuMode Key from opening pipboy
			if (IsMenuModePressed) OSInputGlobals::GetSingleton()->overrideFlags |= 8;

			StopVATSCam();
		}
	}
}

void AutosaveTimerCallback()
{
	int currentTime = timeGlobals->msPassed;
	if (!lastSaveTime) lastSaveTime = currentTime;

	// autosave the game every g_iAutosaveTimeMS milliseconds
	if (currentTime >= lastSaveTime + g_iAutosaveTimeMS)
	{
		SaveGameManager* mgr = SaveGameManager::GetSingleton();

		// only set the autosave timer if it's already 0
		if (mgr->autoSaveTimer == 0 && CanSaveNow())
		{
			mgr->autoSaveTimer = 5; // queue a save with 5 frame delay to ensure pipboy/dialogue aren't in transition states
		}
	}
}

typedef void (*fp)();
std::list<fp> PCFunctionCallbacks;
void __fastcall PCFunctionHook(PlayerCharacter* pc, void* dummyEDX, float timeSinceLastFrame)
{
	ThisCall(0x774840, pc, timeSinceLastFrame); // call wrapped function

	for (fp callback : PCFunctionCallbacks)
	{
		callback();
	}
}

double lastItemWeight = -1.0F;
bool GetWouldCrossHairRefOverencumberPlayer()
{
	TESObjectREFR* ref = (*(HUDMainMenu * *)(0x10762B4))->crosshairRef;
	if (!ref) return false;

	float currentCarryWeight = g_thePlayer->avOwner.GetActorValue(kAVCode_CarryWeight);
	float inventoryWeight = g_thePlayer->avOwner.GetActorValue(kAVCode_InventoryWeight);

	return (inventoryWeight + lastItemWeight) >= (currentCarryWeight + 1);
}

_declspec(naked) void WeightColorHook()
{
	static const UInt32 retnAddr = 0x64B970;
	_asm
	{
		call GetWouldCrossHairRefOverencumberPlayer
		test al, al
		je noEncumber
		fld dword ptr ds : [0xDBCBD0] // 2.0 for systemColor making it red
		jmp done

		noEncumber :
		fld1
			done :
		mov ecx, dword ptr ds : [0x10762B4]
			jmp retnAddr
	}
}

double __fastcall GetItemWeightHook(void* thiss, void* dummyEDX, int a2, int a3, int a4)
{
	SInt16 stackSize = 1;
	auto ref = HUDMainMenu::GetSingleton()->crosshairRef;
	if (ref)
	{
		ExtraCount* pXCount = GetExtraType(ref->extraDataList, Count);
		if (pXCount) stackSize = pXCount->count;
	}
	lastItemWeight = ThisCall<double>(0x47CB80, thiss, a2, a3, a4) * stackSize;
	return lastItemWeight;
}

double __fastcall GetItemValueHook(void* thiss)
{
	auto ref = HUDMainMenu::GetSingleton()->crosshairRef;
	int count = 1;
	if (ref)
	{
		ExtraCount* pXCount = GetExtraType(ref->extraDataList, Count);
		if (pXCount) count = pXCount->count;
	}
	return ThisCall<double>(0x47D120, thiss) * count;
}

__declspec(naked) void ShowMoreTypesHook()
{
	static const UInt32 retnAddr = 0x64BBAA;
	_asm
	{
		mov eax, dword ptr ds : [0x10762B4] // g_HUDMainMenu
		mov ecx, eax
		mov ecx, [eax + 0x188] // crosshairRef
		mov ecx, [ecx + 0x1C] // baseForm
		movzx ecx, byte ptr[ecx + 4]
		cmp ecx, kFormType_Book
		jne notBook
		or bl, 0xF8

		notBook:
		jmp retnAddr
	}
}

_declspec(naked) void OutOfBoundsTCLCheck()
{
	static const UInt32 resetPositionAddr = 0x8F9CB3;
	static const UInt32 noResetAddr = 0x8F9CDD;
	_asm
	{
		test	al, al
		je		noReset

		cmp		byte ptr ds : [0x106CAFD] , 0 // g_bIsCollisionToggled
		jne		noReset

		mov		eax, dword ptr ds : [directInputAddr]
		add		eax, dword ptr ds : [g_iDisableCollisionKey]
		cmp		byte ptr[eax], 0
		jnz		noReset

		test	esi, esi
		jmp		resetPositionAddr
		noReset :
		jmp		noResetAddr
	}
}

void RefreshPlayerScale()
{
	float currentScale = g_thePlayer->scale;

	ThisCall(0x4EBB30, g_thePlayer, currentScale);
}

__declspec(naked) void SwitchPOVHook(bool isToFirstPerson)
{
	_asm
	{
		cmp isToFirstPerson, 1
		je dontRefresh
		call RefreshPlayerScale

	dontRefresh :
		pop ecx
		pop edi
		pop esi
		pop ebp
		pop ebx
		add esp, 0x74
		retn 4
	}
}

/* Makes the game reevaluate the prompt string if the state of the shift key was changed */
_declspec(naked) void ShouldCalculateHudPromptHook()
{
	static const UInt32 doEvaluateAddr = 0x64A2EA;
	static const UInt32 skipEvalAddr = 0x64A1BE;
	static bool lastShiftState = false;
	_asm
	{
		jne doEval
		mov		ecx, dword ptr ds : [directInputAddr]
		mov		cl, byte ptr[ecx + LSHIFT]
		jne		doEval

		cmp		cl, byte ptr ds : [lastShiftState]
		jne		doEval
		jmp		skipEvalAddr

		doEval :
		mov		byte ptr ds : [lastShiftState] , cl
		jmp		doEvaluateAddr
	}
}

bool __stdcall TESBoundObject__Activate__QuickUse(TESBoundObject* item, Actor* actor, UInt8 a3, int a4, int a5)
{
	bool result = TESBoundObject__Activate(item, actor, a3, a4, a5);
	if (result && actor == g_thePlayer && IsShiftHeld())
	{
		TESForm* base = ((TESObjectREFR*)item)->baseForm;

		// if item is stimpak don't use if health full
		if (base != GetDefaultObject(0) || g_thePlayer->GetHealthPercent() < 1.0F)
		{
			//  JIP EquipItemAlt
			ExtraContainerChanges::EntryDataList* entryList = (ExtraContainerChanges::EntryDataList*)actor->GetContainerChangesList();
			if (entryList)
			{
				void* entry = entryList->FindForItem(base);
				if (entry) (actor->EquipItemAlt(entry, 0, 0));
			}
		}
	}
	return result;
}

static const char* usePrompt = "Use";
static const char* equipPrompt = "Equip";
_declspec(naked) char* TakeItemPromptHook()
{
	static const UInt32 retnAddr = 0x64B026;
	_asm
	{
		push 1
		// check if shift is held
		mov		edx, dword ptr ds : [directInputAddr]
		cmp		byte ptr[edx + LSHIFT], 0
		je		noChangePrompt

		// check item is type Ingestible, Weapon or Armor
		mov edx, dword ptr ss : [esp + 0x38] // typeID
		cmp		edx, kFormType_AlchemyItem
		jne		checkIsWeapon
		push dword ptr ds : [usePrompt]
		jmp retnAddr

		checkIsWeapon :
		cmp edx, kFormType_Weapon
			jne checkIsArmor
			jmp changePrompt

			checkIsArmor :
		cmp edx, kFormType_Armor
			jne noChangePrompt

			changePrompt :
		push dword ptr ds : [equipPrompt]
			jmp retnAddr

			noChangePrompt :
		push[eax + 4]
			jmp retnAddr
	}
}

_declspec(naked) char* StealItemPromptHook()
{
	_asm
	{
		// check if shift is held
		mov		eax, dword ptr ds : [directInputAddr]
		cmp		byte ptr[eax + LSHIFT], 0
		je		noChangePrompt

		// check item is type Ingestible, Weapon or Armor
		mov eax, dword ptr ss : [esp + 0x38] // typeID
		cmp		eax, kFormType_AlchemyItem
		jne		checkIsWeapon
		mov eax, [usePrompt]
		ret

		checkIsWeapon :
		cmp eax, kFormType_Weapon
			jne checkIsArmor
			jmp changePrompt
			checkIsArmor :
		cmp eax, kFormType_Armor
			jne noChangePrompt

			changePrompt :
		mov		eax, [equipPrompt]
			ret
			noChangePrompt :
		mov eax, dword ptr ds : [0xF65490] // sSteal
			ret
	}
}

UInt16 Actor::GetLevel()
{
	return ThisCall<UInt16>(0x6F4CD0, this);
}

bool GetShouldShowLevelUpMenu()
{
	return g_thePlayer->GetLevel() % g_iLevelsPerPerk == 0;
}

_declspec(naked) void LevelUpPerkHook()
{
	static const UInt32 retnAddr = 0x6573CC;
	_asm
	{
		add edi, 0x11C

		push edi

		call GetShouldShowLevelUpMenu
		test al, al

		pop edi

		jmp retnAddr
	}
}

_declspec(naked) void PickupPromptTakeBookHook()
{
	// ebp contains crosshair ref
	static const UInt32 retnAddr = 0x64B1F4;
	_asm
	{
		call IsShiftHeld
		test al, al
		je shiftNotHeld
		// check if book has skill
		mov ecx, [ebp + 0x1C] // crosshairRef->baseForm
		cmp byte ptr[ecx + 0xC1], 0xFF
		je hasNoSkill

		// check if the canBeTaken flag is set
		mov al, byte ptr ds : [ecx + 0xC0]
		shr al, 1
		and al, 1
		jne cantBeTaken

		mov eax, dword ptr ds : [0x10733D8] // sTargetTypeRead
		jmp done

		shiftNotHeld :
	hasNoSkill:
	cantBeTaken:
		mov eax, dword ptr ds : [0x010733C4]
			done :
			mov eax, [eax + 4]
			jmp retnAddr
	}
}

bool __fastcall DialogMenu__HandleKeyboardInput(DialogMenu* menu, void* edx, char key)
{
	if (key < '0' || key > '9' || menu->IsShowingText()) return false;
	int num = (key - '0' - 1) % 10; // 1 indexed

	Tile* toClick = menu->topicList.GetNthTile(num);

	menu->HandleClick(-1, toClick);

	return true;
}

static bool isBackwardsAutowalk = false;
static bool shouldNotStopAutoWalk = false;
void __fastcall HandleAutowalk(OSInputGlobals* inputGlobals, void* edx, ControlCode key, KeyState state)
{
	if (inputGlobals->GetControlState(AutoMove, isPressed))
	{
		g_thePlayer->autoMove = !g_thePlayer->autoMove;
		if (g_thePlayer->autoMove)
		{
			isBackwardsAutowalk = g_bAllowBackwardsAutowalk && OSInputGlobals::GetSingleton()->GetControlState(Backward, isHeld);
			shouldNotStopAutoWalk = OSInputGlobals::GetSingleton()->GetControlState(Forward, isHeld) ^ isBackwardsAutowalk;
		}
	}

	if (g_thePlayer->autoMove && !(InterfaceManager::GetSingleton()->pipBoyMode == 2) && InterfaceManager::GetSingleton()->currentMode == 1)
	{
		ControlCode keyStartedWith = Forward;
		ControlCode keyToEndWith = Backward;

		if (isBackwardsAutowalk)
		{
			keyStartedWith = Backward;
			keyToEndWith = Forward;
		}

		bool isForwardHeld = inputGlobals->GetControlState(keyStartedWith, isHeld);
		if (shouldNotStopAutoWalk)
		{
			if (!isForwardHeld)
			{
				shouldNotStopAutoWalk = false;
			}
			isForwardHeld = false;
		}

		if (isForwardHeld || inputGlobals->GetControlState(keyToEndWith, isHeld))
		{
			g_thePlayer->autoMove = 0;
		}
		else
		{
			inputGlobals->SetControlHeld(keyStartedWith);
		}
	}
}

static bool isFlycamAutowalk = false;
void HandleFlycamAutowalk()
{
	OSInputGlobals* inputGlobals = OSInputGlobals::GetSingleton();
	if (inputGlobals->GetControlState(AutoMove, isPressed))
	{
		isFlycamAutowalk = !isFlycamAutowalk;
		if (isFlycamAutowalk)
		{
			isBackwardsAutowalk = g_bAllowBackwardsAutowalk && OSInputGlobals::GetSingleton()->GetControlState(Backward, isHeld);
			shouldNotStopAutoWalk = OSInputGlobals::GetSingleton()->GetControlState(Forward, isHeld) ^ isBackwardsAutowalk;
		}
	}

	if (isFlycamAutowalk)
	{
		ControlCode keyStartedWith = Forward;
		ControlCode keyToEndWith = Backward;

		if (isBackwardsAutowalk)
		{
			keyStartedWith = Backward;
			keyToEndWith = Forward;
		}

		bool isForwardHeld = inputGlobals->GetControlState(keyStartedWith, isHeld);
		if (shouldNotStopAutoWalk)
		{
			if (!isForwardHeld)
			{
				shouldNotStopAutoWalk = false;
			}
			isForwardHeld = false;
		}

		if (isForwardHeld || inputGlobals->GetControlState(keyToEndWith, isHeld))
		{
			isFlycamAutowalk = 0;
		}
		else
		{
			inputGlobals->SetControlHeld(keyStartedWith);
		}
	}
}

float GetFlycamFrameDependentScale()
{
	static float* lastFlyCamTime = (float*)0x107BE04;

	float time = timeGetTime();
	float scale = 0;

	float newTime = (time - *lastFlyCamTime) / 100.0F;
	scale = fmin(newTime, 10.0F);

	*lastFlyCamTime = time;
	return scale;
}

static float frameNormalizationFactor;
static float flycamCurrentSpeed = 15.0F;
float g_fScrollSpeedScale = 1.0F;

void HandleFlycamMousewheelSpeedChange(OSInputGlobals* inputGlobals)
{
	int mouseWheelScroll = inputGlobals->mouseWheelScroll;
	if (mouseWheelScroll)
	{
		float deltaSpeed = (mouseWheelScroll / 120.0F) * 8; // the mousewheel scroll increases in increments of 120, multiplying by 8 because otherwise the change is too slow
		if (inputGlobals->GetControlState(ControlCode::Run, isHeld)) deltaSpeed *= 2.0F;
		if (inputGlobals->GetControlState(ControlCode::Aim, isHeld)) deltaSpeed *= 0.5F;

		flycamCurrentSpeed += deltaSpeed * g_fScrollSpeedScale;
		if (flycamCurrentSpeed < 0) flycamCurrentSpeed = 0;
	}
}

float g_fRunSpeedMult = 2.0F;
float g_fAimSpeedMult = 0.5F;
float g_fRotateSpeedMult = 1.0F;
float* fUFOCamSpeedMult = (float*)0x107BB94;

void __fastcall FlycamMovementHook(NiPoint3* deltaMove, NiMatrix33* matrix)
{
	deltaMove->x = 0;
	deltaMove->y = 0;
	deltaMove->z = 0;

	OSInputGlobals* inputGlobals = OSInputGlobals::GetSingleton();

	// scale flycam speed if mousewheel pressed
	HandleFlycamMousewheelSpeedChange(inputGlobals);

	HandleFlycamAutowalk();

	// scaling the movement speed is necessary to normalize differences in frame rates
	frameNormalizationFactor = GetFlycamFrameDependentScale();

	// movement
	if (inputGlobals->GetControlState(ControlCode::Forward, isHeld))
	{
		deltaMove->y += flycamCurrentSpeed;
	}
	if (inputGlobals->GetControlState(ControlCode::Backward, isHeld))
	{
		deltaMove->y -= flycamCurrentSpeed;
	}
	if (inputGlobals->GetControlState(ControlCode::Left, isHeld))
	{
		deltaMove->x -= flycamCurrentSpeed;
	}
	if (inputGlobals->GetControlState(ControlCode::Right, isHeld))
	{
		deltaMove->x += flycamCurrentSpeed;
	}

	// translate from absolute movement to relative to the player
	NiPoint3 translatedMovement;
	translatedMovement.x = matrix->cr[0][2] * deltaMove->z + matrix->cr[0][0] * deltaMove->x + matrix->cr[0][1] * deltaMove->y;
	translatedMovement.y = matrix->cr[1][0] * deltaMove->x + matrix->cr[1][1] * deltaMove->y + matrix->cr[1][2] * deltaMove->z;
	translatedMovement.z = deltaMove->z * matrix->cr[2][2] + deltaMove->y * matrix->cr[2][1] + deltaMove->x * matrix->cr[2][0];

	// rotation
	if (inputGlobals->GetKeyState(Z, isHeld))
	{
		PlayerCharacter::GetSingleton()->flycamZRot -= 0.1F * frameNormalizationFactor * g_fRotateSpeedMult;
	}
	if (inputGlobals->GetKeyState(C, isHeld))
	{
		PlayerCharacter::GetSingleton()->flycamZRot += 0.1F * frameNormalizationFactor * g_fRotateSpeedMult;
	}

	if (inputGlobals->GetControlState(ControlCode::Jump, isHeld))
	{
		translatedMovement.z += flycamCurrentSpeed;
	}
	if (inputGlobals->GetControlState(ControlCode::Crouch, isHeld))
	{
		translatedMovement.z -= flycamCurrentSpeed;
	}

	// scale movement if running or aiming
	if (inputGlobals->GetControlState(ControlCode::Run, isHeld))
	{
		translatedMovement.Scale(g_fRunSpeedMult);
	}
	if (inputGlobals->GetControlState(ControlCode::Aim, isHeld))
	{
		translatedMovement.Scale(g_fAimSpeedMult);
	}

	// normalize movement and scale based on the game's ini setting
	translatedMovement.Scale(frameNormalizationFactor * *fUFOCamSpeedMult);

	PlayerCharacter* pc = PlayerCharacter::GetSingleton();
	pc->flycamPosX += translatedMovement.x;
	pc->flycamPosY += translatedMovement.y;
	pc->flycamPosZ += translatedMovement.z;
}

_declspec(naked) bool ToggleFlycamHook()
{
	_asm
	{
		mov byte ptr ds : [isFlycamAutowalk] , 0
		mov eax, 0x76D870
		jmp eax
	}
}

bool __fastcall TutorialMenu__HandleSpecialInputKey(Menu* menu, void* dummyEDX, int key, Tile* tile)
{
	if (key == MenuSpecialKeyboardInputCode::kTab)
	{
		menu->HandleClick(3, NULL);
		return true;
	}
	return false;
}

bool __fastcall VATSMenu__HandleSpecialInputKey(Menu* menu, void* dummyEDX, int key, Tile* tile)
{
	if (key == MenuSpecialKeyboardInputCode::kTab)
	{
		menu->HandleClick(5, NULL);
		return true;
	}
	return false;
}

bool __fastcall VATSCheckIsSpaceBarPressed(OSInputGlobals* inputGlobals, void* edx, int key, KeyState state)
{
	if (inputGlobals->GetMouseState(key, state)) return true;
	return inputGlobals->GetKeyState(SpaceBar, isPressed);
}

bool __fastcall InterfaceManager__HandleKeyPressHook(InterfaceManager* im, void* edx, Menu* frontmostMenu, MenuSpecialKeyboardInputCode code, float a4)
{
	// if an arrow key was pressed, stop the mouse taking priority
	if (code >= MenuSpecialKeyboardInputCode::kUpArrow && code <= MenuSpecialKeyboardInputCode::kLeftArrow)
	{
		im->hasMouseMoved = false;
	}
	return ThisCall<bool>(0x6240C0, im, frontmostMenu, code, a4);
}

_declspec(naked) void GetHitCheckGodmode()
{
	static const UInt32 doIMODAddr = 0x71DB04;
	static const UInt32 skipAddr = 0x71DBBE;
	_asm
	{
		jne skip
		cmp byte ptr ds : [0x107BA65] , 0 // g_bIsGodMode
		jne skip
		jmp doIMODAddr
		skip :
		jmp skipAddr
	}
}

float scopeZoomAmount = 1.0F;
int bufferedScopeZoom = 0;
TESObjectWEAP* lastScopeWeapon = NULL;
UInt32 lastScopeTime = 0;
void __fastcall ScopeZoomHook(float* fov, TESObjectWEAP* weap)
{
	HUDMainMenu* hud = HUDMainMenu::GetSingleton();

	UInt32 currentTime = timeGlobals->msPassed;
	if (!hud->isUsingScope)
	{
		if (currentTime - lastScopeTime > g_iScopeResetTimeMS)
		{
			scopeZoomAmount = 1.0F;
		}
		if (!g_bZoomableNonScopedWeapons) return;
	}
	else
	{
		lastScopeTime = currentTime;
	}

	if (g_bResetZoomOnWeaponChange && (weap != lastScopeWeapon))
	{
		scopeZoomAmount = 1.0F;
		lastScopeWeapon = weap;
	}

	// assume any scoped weapon with no projectile is binoculars
	if (g_bZoomBinocularsOnly && weap->projectile != NULL) return;

	/* check the mousewheel and add to a buffer that's checked every frame for a smooth transition */
	int mouseWheel = OSInputGlobals::GetSingleton()->mouseWheelScroll;
	if (mouseWheel)
	{
		if (mouseWheel > 0)
		{
			if (g_bSmoothScrollZoom)
			{
				if (bufferedScopeZoom > 0) bufferedScopeZoom = 0;
				bufferedScopeZoom -= 4;
			}
			else
			{
				bufferedScopeZoom = -1;
			}
		}
		else
		{
			if (g_bSmoothScrollZoom)
			{
				if (bufferedScopeZoom < 0) bufferedScopeZoom = 0;
				bufferedScopeZoom += 4;
			}
			else
			{
				bufferedScopeZoom = 1;
			}
		}
	}

	if (bufferedScopeZoom)
	{
		if (bufferedScopeZoom > 0)
		{
			bufferedScopeZoom--;
			scopeZoomAmount += IsShiftHeld() ? g_fShiftZoomModifier * g_fScopeZoomRate : g_fScopeZoomRate;
		}
		else
		{
			bufferedScopeZoom++;
			scopeZoomAmount -= IsShiftHeld() ? g_fShiftZoomModifier * g_fScopeZoomRate : g_fScopeZoomRate;
		}
		if (scopeZoomAmount > g_fMaxScopeZoomMult) scopeZoomAmount = g_fMaxScopeZoomMult;
		else if (scopeZoomAmount < g_fMinScopeZoomMult) scopeZoomAmount = g_fMinScopeZoomMult;
	}

	float scopedFOV = *fov * scopeZoomAmount;

	// cap the min/max zoom
	if (scopedFOV < g_fMinScopeFOV)
	{
		scopedFOV = g_fMinScopeFOV;
		scopeZoomAmount = scopedFOV / *fov;
	}
	else if (scopedFOV > g_fMaxScopeFOV)
	{
		scopedFOV = g_fMaxScopeFOV;
		scopeZoomAmount = scopedFOV / *fov;
	}
	*fov = scopedFOV;
}

enum SliderColor
{
	red,
	green,
	blue
};

bool IsPipboyColorHUDColor = false;
void HandleColorSlider(StartMenuUserOption* option, SliderColor sliderColor)
{
	DListNode<SystemColorManager::SystemColor>* HUDMainColorNode = SystemColorManager::GetSingleton()->sysColors.Head();
	DListNode<SystemColorManager::SystemColor>* StartMenuColorNode = SystemColorManager::GetSingleton()->sysColors.Head()->Advance(SystemColorManager::SystemColorNodes::kStartMenu - 1);
	Color color;
	color.rgba = HUDMainColorNode->data->GetColor();

	if (StartMenu::GetSingleton() && StartMenu::GetSingleton()->flags & StartMenu::AreOptionsInitialised)
	{
		UInt8 newValue = (option->currValue / (option->numOptions - 1.0F)) * 255;
		switch (sliderColor)
		{
		case SliderColor::red:
			color.r = newValue;
			break;
		case SliderColor::green:
			color.g = newValue;
			break;
		case SliderColor::blue:
			color.b = newValue;
			break;
		}
		HUDMainColorNode->data->SetColor(color.rgba);
		StartMenuColorNode->data->SetColor(color.rgba);
		ThisCall(0xBEF410, InterfaceManager::GetSingleton()->menuRoot, SystemColorManager::SystemColorNodes::kHUDMain, 0);
		ThisCall(0xBEF410, InterfaceManager::GetSingleton()->menuRoot, SystemColorManager::SystemColorNodes::kStartMenu, 0);

		// update the pipboy color too if it's set to the hud color
		if (IsPipboyColorHUDColor)
		{
			SystemColorManager::GetSingleton()->SetColor(SystemColorManager::kPipBoy, color.rgba);
			ThisCall(0xBEF410, InterfaceManager::GetSingleton()->menuRoot, SystemColorManager::kPipBoy, 0);
		}
	}
	else
	{
		// initialise the slider

		UInt32 current;
		switch (sliderColor)
		{
		case SliderColor::red:
			current = color.r;
			break;
		case SliderColor::green:
			current = color.g;
			break;
		case SliderColor::blue:
			current = color.b;
			break;
		}

		float sliderVal = current / 255.0F * (option->numOptions - 1);
		option->currValue = sliderVal;
		option->defaultValue = sliderVal;
	}
}

void __cdecl redSliderCallback(StartMenuUserOption* option)
{
	HandleColorSlider(option, SliderColor::red);
}

void __cdecl greenSliderCallback(StartMenuUserOption* option)
{
	HandleColorSlider(option, SliderColor::green);
}

void __cdecl blueSliderCallback(StartMenuUserOption* option)
{
	HandleColorSlider(option, SliderColor::blue);
}

StartMenuUserOption* redSlider;
StartMenuUserOption* blueSlider;
StartMenuUserOption* greenSlider;

void __cdecl HUDColorSettingCallback(StartMenuUserOption* option)
{
	CdeclCall(0x679A20, option);

	if (!(StartMenu::GetSingleton()->flags & StartMenu::StartMenuFlags::AreOptionsInitialised)) return;

	StartMenu::GetSingleton()->flags &= ~StartMenu::StartMenuFlags::AreOptionsInitialised;

	redSliderCallback(redSlider);
	blueSliderCallback(blueSlider);
	greenSliderCallback(greenSlider);

	StartMenu::GetSingleton()->flags |= StartMenu::StartMenuFlags::AreOptionsInitialised;

	redSlider->UpdateVisibility();
	blueSlider->UpdateVisibility();
	greenSlider->UpdateVisibility();

	DListNode<SystemColorManager::SystemColor>* HUDMainColorNode = SystemColorManager::GetSingleton()->sysColors.Head();
	DListNode<SystemColorManager::SystemColor>* StartMenuColorNode = SystemColorManager::GetSingleton()->sysColors.Head()->Advance(SystemColorManager::SystemColorNodes::kStartMenu - 1);
	Color color;
	color.rgba = HUDMainColorNode->data->GetColor();
	StartMenuColorNode->data->SetColor(color.rgba);
	ThisCall(0xBEF410, InterfaceManager::GetSingleton()->menuRoot, SystemColorManager::SystemColorNodes::kStartMenu, 0);
}

void __fastcall AddRGBSlidersToSettingsMenu(BSSimpleArray<StartMenuUserOption*>* settingsMenuOptions, StartMenuUserOption* HUDColorSetting)
{
	HUDColorSetting->onSelection = HUDColorSettingCallback;
	settingsMenuOptions->Append(HUDColorSetting);

	redSlider = StartMenuUserOption::Create("HUD Red", redSliderCallback, StartMenuUserOption::kDisplayMenu, StartMenuUserOption::UserOptionType::kSlider, 16, 0, 0);
	settingsMenuOptions->Append(redSlider);

	greenSlider = StartMenuUserOption::Create("HUD Green", greenSliderCallback, StartMenuUserOption::kDisplayMenu, StartMenuUserOption::UserOptionType::kSlider, 16, 0, 0);
	settingsMenuOptions->Append(greenSlider);

	blueSlider = StartMenuUserOption::Create("HUD Blue", blueSliderCallback, StartMenuUserOption::kDisplayMenu, StartMenuUserOption::UserOptionType::kSlider, 16, 0, 0);
	settingsMenuOptions->Append(blueSlider);
}

_declspec(naked) void StartMenuSetupHUDColorButtonHook()
{
	_asm
	{
		mov edx, edi
		call AddRGBSlidersToSettingsMenu
	done:
		push 0x30 // size
		mov ecx, 0x1090A78 // g_formHeap
		push 0x682725 // retnAddr
		mov eax, 0x86B930 // GameHeapAlloc
		jmp eax
	}
}


enum PipboyColors
{
	kGreen,
	kBlue,
	kAmber,
	kWhite,
	kHUD
};

UInt32* g_HUDColors = (UInt32*)0xF6B3D8;
void __cdecl PipboyColorToggleCallback(StartMenuUserOption* option)
{
	SystemColorManager* sysColorMgr = SystemColorManager::GetSingleton();

	if ((StartMenu::GetSingleton()->flags & StartMenu::StartMenuFlags::AreOptionsInitialised))
	{
		// button was pressed after initialisation
		UInt32 color;
		if (option->currValue == kHUD)
		{
			color = sysColorMgr->GetColor(SystemColorManager::kHUDMain);
		}
		else
		{
			color = g_HUDColors[option->currValue];
		}

		sysColorMgr->SetColor(SystemColorManager::kPipBoy, color);

		// refresh the pipboy
		ThisCall(0xBEF410, InterfaceManager::GetSingleton()->menuRoot, SystemColorManager::kPipBoy, 0);
	}
	else
	{
		// in initialisation
		option->defaultValue = kAmber;
		option->currValue = 0;

		int index;
		while (1)
		{
			index = option->currValue;
			UInt32 pipboyColor = sysColorMgr->GetColor(SystemColorManager::kPipBoy);
			if (g_HUDColors[index] == pipboyColor)
			{
				break;
			}

			if (++option->currValue >= option->numOptions)
			{
				// set the slider to be "HUD" since the pipboy color wasn't a default color
				UInt32 hudColor = sysColorMgr->GetColor(SystemColorManager::kHUDMain);
				if (pipboyColor == hudColor)
				{
					option->currValue = kHUD;
				}
				else
				{
					option->currValue = option->defaultValue;
				}
				break;
			}

		}
	}

	IsPipboyColorHUDColor = (option->currValue == kHUD);
}


StartMenuUserOption* __cdecl SettingsMenuPipboyColorHook(StartMenuUserOption* a1, char* str, void (*onSelection)(StartMenuUserOption*), StartMenuOption::WhichMenus flags, UInt32 type, signed int numOptions, int buttonWidth, char* option1, char* option2, char* option3, char* option4)
{
	return CdeclCall<StartMenuUserOption*>(0x67A6C0, a1, str, PipboyColorToggleCallback, flags, type, 5, buttonWidth, option1, option2, option3, option4, "HUD");
}

_declspec(naked) void InventoryCheckIsItemWornHook()
{
	_asm
	{
		call edx
		test al, al
		jnz retnFalse
		mov eax, 0x47D260
		push 0
		call eax
		jmp done
		//		call InventoryCheckIsItemWorn

		retnFalse :
		xor al, al
			done :
		pop edi
			pop esi
			pop ebp
			ret
	}
}


Tile* consoleBackground = NULL;
bool InjectHUDConsoleBackground()
{
	HUDMainMenu* hud = HUDMainMenu::GetSingleton();
	if (!hud) return false;

	Tile* hudMenuTile = hud->tile;

	consoleBackground = hudMenuTile->ReadXML("data\\menus\\prefabs\\lStewieAl\\ConsoleBackground.xml");
	return consoleBackground != NULL;
}

static UInt32 lastSelectedRefID = 0;
void* OnConsoleOpen()
{
	if (lastSelectedRefID)
	{
		TESObjectREFR* ref = (TESObjectREFR*)LookupFormByID(lastSelectedRefID);
		InterfaceManager::GetSingleton()->selectableRefs.Append(ref);

		// set the selected ref and print the debug line
		ThisCall(0x6242F0, InterfaceManager::GetSingleton()); // InterfaceManager::HandleSelectedRefChange
	}

	if (consoleBackground)
	{
		consoleBackground->SetFloat(kTileValue_visible, 1.0F, 1);
	}

	consoleOpenTime = timeGlobals->msPassed;
	return CdeclCall<void*>(0xBFB7C0, 1);
}

void* OnConsoleClose()
{
	if (g_bKeepSelectedConsoleRef)
	{
		InterfaceManager* im = InterfaceManager::GetSingleton();
		TESObjectREFR* selectedRef = im->debugSelection;

		if (selectedRef) lastSelectedRefID = selectedRef->refID;
		else lastSelectedRefID = 0;

		// remove all the previous selectable refs, to avoid 'use after free' crashes if the refs are unloaded
		im->selectableRefs.RemoveAll();
	}

	if (consoleBackground)
	{
		consoleBackground->SetFloat(kTileValue_visible, 0.0F, 1);
	}

	// ignore the time the console was open for the autosave timer
	lastSaveTime += (timeGlobals->msPassed - consoleOpenTime);
	return CdeclCall<void*>(0xBFB7C0, 1);
}

void __fastcall FormatWeaponAmmoString(TESObjectWEAP* weap, void* edx, char* dest, int bufLen, char* format, char* ammoName, int clip, int totalReserveRounds)
{
	if (weap->ammoUse > 1)
	{
		sprintf(dest, "%s x %i (%i/%i)", ammoName, weap->ammoUse, clip, totalReserveRounds);
	}
	else
	{
		sprintf(dest, format, ammoName, clip, totalReserveRounds);
	}
}

_declspec(naked) void FormatWeaponAmmoStringHook()
{
	_asm
	{
		mov edi, [esp + 0x30]
		mov ebp, [esp + 0x28]
		push 0x61BF87 // retnAddr skips 'add esp, 0x18'
		mov ecx, esi
		jmp FormatWeaponAmmoString
		ret
	}
}

_declspec(naked) void ShouldHideQuestTextHook()
{
	_asm
	{
		je done
		cmp ecx, 0x12
		je done
		cmp ecx, 0x15
	done:
		ret
	}
}

void __inline SetShouldActorsFadeIn(bool fade = 1)
{
	// sets a byte in HighProcess::Init determining fade type
	SafeWrite8(0x73AB1F, fade);
}

void __fastcall ResetHighProcessShouldFadeInAfterFrameDelay(InterfaceManager* im)
{
	// wrap MainUILoop to wait 10 frames before restoring the original "Actor Fade In"
	static UInt8 callcount = 0;
	if (++callcount > 10)
	{
		SetShouldActorsFadeIn(true);

		callcount = 0;

		// remove this wrapper
		WriteRelJump(0x61923F, 0x6275F0);
	}
	ThisCall(0x6275F0, im);
}

void __stdcall OnCellChange(void* ignore)
{
	SetShouldActorsFadeIn(false);
	WriteRelJump(0x61923F, UInt32(ResetHighProcessShouldFadeInAfterFrameDelay));
}

void RemoveRenderer180CriticalSections()
{
	// jump over critical section code
	SafeWrite16(0x873165, 0x0BEB);
	SafeWrite8(0x87317C, 0x13);
	SafeWrite16(0x873189, 0x05EB);

	SafeWrite16(0x88B92F, 0x0BEB);
	SafeWrite8(0x88B942, 0x2F);
	SafeWrite8(0x88B954, 0x4E);
	SafeWrite16(0x88B96B, 0x05EB);

	SafeWrite16(0x88BA7A, 0x0BEB);
	SafeWrite8(0x88BA8D, 0x28);
	SafeWrite8(0x88BA9F, 0x5);
	SafeWrite16(0x88BAAF, 0x05EB);
}

_declspec(naked) void CheckAllowAnimHook()
{
	_asm
	{
		mov ecx, 0x2
		cmp eax, 0xC
		cmove eax, ecx
	originalCode:
		inc eax
		cmp eax, 0x8
		ret
	}
}


void ClosePipboyHook()
{
	// InventoryMenu::SaveCurrentTabScrollPosition
	StdCall(0x653070);

	// call original function
	StdCall(0x660680);
}

DWORD NVACSetLogLineModuleAddress(HMODULE module, LPSTR errorBuffer, DWORD nSize)
{
	UInt32 bytesWritten = GetModuleFileNameA(module, errorBuffer, nSize);

	if (bytesWritten && module && (UInt32)module != 0x00400000)
	{
		// read the error address from the error string,
		// if it's not read it will be 0 which is also acceptable since it's still possible to infer the actual error address
		char errorAddrString[9];
		StrLenCopy(errorAddrString, errorBuffer - 18, 9);

		UInt32 errorAddr = strtoul(errorAddrString, nullptr, 16);
		bytesWritten += sprintf(errorBuffer + bytesWritten, " (%08X)", errorAddr - (UInt32)module + 0x10000000);
	}

	return bytesWritten;
}

tList<char> queuedConsoleMessages;
void ConsoleQueueOrPrint(const char* str, int len)
{
	if (*(ConsoleManager * *)0x1075D18)
	{
		Console_Print("%s", str);
	}
	else
	{
		auto errorStr = (char*)GameHeapAlloc(len + 1);
		strcpy(errorStr, str);

		queuedConsoleMessages.Append(errorStr);
	}
}

void HandleCustomGamesettings(GameSettingCollection* gmsts, const char* filePath)
{
	if (FileExists(filePath))
	{
		CSimpleIniA ini;
		ini.SetUnicode();
		ini.LoadFile(filePath);

		Setting* setting;
		auto keys = ini.GetSection("GameSettings");
		if (!keys) return;

		for (auto it = keys->begin(); it != keys->end(); ++it)
		{
			const char* settingName = ((*it).first.pItem);
			const char* val = (*it).second;

			if (!gmsts->GetGameSetting(settingName, &setting))
			{
				char* buf = (char*)GameHeapAlloc(0x200);
				int len = sprintf(buf, "[lStewieAl's Tweaks] Failed to find GameSetting: %s in file: %s", settingName, filePath);
				ConsoleQueueOrPrint(buf, len);
				GameHeapFree(buf);
				continue;
			}

			switch (*settingName | 0x20)
			{
			case 'i':
				setting->data.i = StrToInt(val);
				break;
			case 'f':
				setting->data.f = strtof(val, nullptr);
				break;
			case 's':
				setting->data.str = strdup(val);
				break;
			default:
				break;
			}
		}
	}
}

void ProcessCustomGamesettings()
{
	GameSettingCollection* gmsts = GameSettingCollection::GetSingleton();
	if (!gmsts) return;

	// handle settings from the tweaks ini
	char INIPath[MAX_PATH];
	GetModuleFileNameA(StewieTweakHandle, INIPath, MAX_PATH);
	strcpy((char*)(strrchr(INIPath, '\\') + 1), INI_NAME);

	HandleCustomGamesettings(gmsts, INIPath);

	// handle settings from the "Data\\NVSE\\Plugins\\Tweaks\\GameSettings" folder
	char* namePtr = StrLenCopy((char*)(strrchr(INIPath, '\\') + 1), "Tweaks\\GameSettings\\", 20); // keep pointer "namePtr" to the end of the string
	MemCopy(namePtr, "*.ini", 6); // and append "*.ini" to INIPath

	for (DirectoryIterator dirIter(INIPath); !dirIter.End(); dirIter.Next())
	{
		if (!dirIter.IsFile()) continue;
		StrCopy(namePtr, dirIter.Get());
		HandleCustomGamesettings(gmsts, INIPath);
	}
}

tList<char> missingModsList;
void __cdecl GetMissingModsString(char* message, int a2, int Src, void* callbackFunction, int a5, int a6, float a7, float a8, int a9, char a10, int a11)
{
	static const UInt32 BUFFER_SIZE = MAX_PATH;
	char missingModsString[BUFFER_SIZE];

	strcpy(missingModsString, *(char**)0xF64FC8); // sSaveGameContentIsMissing
	strcat_s(missingModsString, BUFFER_SIZE, "\r\n\r\n");

	// append ", " instead of newline if more than 16 mods were missing
	char* toAppend = missingModsList.Count() > 16 ? ", " : "\r\n";

	int bufferRemaining = BUFFER_SIZE - (strlen(missingModsString) + 1);
	auto iter = missingModsList.Begin();
	for (; !iter.End(); ++iter)
	{
		char* modName = iter.Get();
		int modNameLength = strlen(modName);
		if ((modNameLength + 6) > bufferRemaining)
		{
			strcat(missingModsString, "...");
			break;
		}
		else
		{
			strcat(missingModsString, modName);
			strcat(missingModsString, toAppend);
			bufferRemaining -= (modNameLength + 2);
		}
	}

	// strip the final 2 characters if the iterator was emptied (otherwise the end of the string will be ...)
	if (iter.End())
	{
		missingModsString[strlen(missingModsString) - 1] = '\0';
	}

	missingModsList.DeleteAll();
	CdeclCall(0x619700, missingModsString, a2, Src, callbackFunction, a5, a6, a7, a8, a9, a10, a11); // ShowMessageBox
}

void __cdecl SaveLoadCannotFindFileHook(char* format, char* modName)
{
	EqualStringMatcher stringMatcher = EqualStringMatcher(modName);
	if (!missingModsList.Find(stringMatcher))
	{
		char* name = (char*)GameHeapAlloc(strlen(modName) + 1);
		strcpy(name, modName);

		missingModsList.Insert(name);
	}
	// call wrapped function
	CdeclCall(0x6CD570, format, modName);
}

const char* newLine = ".\r\n";
char MarkerAddedNameBuffer[MAX_PATH];
char* __fastcall GetMarkerName(TESObjectREFR* ref)
{
	MarkerAddedNameBuffer[0] = '\0';

	ExtraMapMarker::MarkerData* markerData = ThisCall<ExtraMapMarker::MarkerData*>(0x4E75E0, ref);
	if (markerData)
	{
		const char* name = markerData->fullName.name.CStr();
		if (name && *name)
		{
			strcpy_s(MarkerAddedNameBuffer, MAX_PATH, name);
			strcat_s(MarkerAddedNameBuffer, newLine);
		}
	}
	strcat_s(MarkerAddedNameBuffer, *(char**)0xF6381C); // sMapMarkerAdded

	return MarkerAddedNameBuffer;
}

_declspec(naked) void ShowMapMarkerMessageHook()
{
	static const UInt32 retnAddr = 0x526334;
	_asm
	{
		push ecx
		mov ecx, [esp + 0x8] // ref
		call GetMarkerName
		fld ds : [0xDBCBD0]
		jmp retnAddr
	}
}

int __fastcall HackingGetShouldRemoveDud(void* rng, HackingMenu* menu, int _4)
{
	// if no attempts have been made, don't replenish allowance
	if (menu->attemptsRemaining == menu->maxAttemptsRemaining) return true;

	// call wrapped function
	return ThisCall<int>(0x86C4B0, rng, _4); // GetRandomNumberBelow(4)
}

_declspec(naked) int __fastcall HackingGetShouldRemoveDudHook(void* rng)
{
	_asm
	{
		mov edx, esi
		jmp HackingGetShouldRemoveDud
	}
}

tList<char> hackingGuesses;
bool __fastcall HackingCheckIsNewStr(char* str)
{
	EqualStringMatcher stringMatcher = EqualStringMatcher(str);
	if (hackingGuesses.Find(stringMatcher)) return false;

	char* guess = (char*)GameHeapAlloc(strlen(str) + 1);
	strcpy(guess, str);

	hackingGuesses.Insert(guess);
	return true;
}

__declspec(naked) void HackingMenuCheckStringHook()
{
	static const UInt32 newStrAddr = 0x643B44;
	static const UInt32 skipAddr = 0x643EF4;
	static const UInt32 nonWordAddr = 0x64388A;
	_asm
	{
		pop ecx
		test eax, eax
		je nonWord

	checkIsRepeatedStr:
		mov ecx, edi // str
		call HackingCheckIsNewStr
		test al, al
		je skip
		jmp newStrAddr
	skip:
		jmp skipAddr

	nonWord:
		jmp nonWordAddr

	}
}


void __fastcall HackingMenuFreeHook(HackingMenu* menu)
{
	// HackingMenu::Free
	ThisCall(0x6421E0, menu);
	hackingGuesses.DeleteAll();
}

_declspec(naked) void OnEnterInteriorFadeHook()
{
	static const UInt32 retnAddr = 0x43A400;
	_asm
	{
		push 1
		push dword ptr ds : [0xF49358] // fFadeToBlackSeconds
		jmp retnAddr
	}
}

typedef HRESULT(__stdcall* D3DXCreateTextureFromFileInMemoryEx_)(_In_    void* pDevice,
	_In_    LPCVOID            pSrcData,
	_In_    UINT               SrcDataSize,
	_In_    UINT               Width,
	_In_    UINT               Height,
	_In_    UINT               MipLevels,
	_In_    DWORD              Usage,
	_In_    int                Format,
	_In_    int                Pool,
	_In_    DWORD              Filter,
	_In_    DWORD              MipFilter,
	_In_    int                ColorKey,
	_Inout_ LPVOID             pSrcInfo,
	_Out_   PALETTEENTRY* pPalette,
	_Out_   LPVOID             ppTexture);

enum d3
{
	D3DFMT_UNKNOWN = 0,
	D3DX_DEFAULT = -1,
	D3DPOOL_DEFAULT = 0
};

D3DXCreateTextureFromFileInMemoryEx_ D3DXCreateTextureFromFileInMemoryEx;

HRESULT __stdcall CreateTextureHook(void* pDevice, LPCVOID pSrcData, UINT SrcDataSize, void* ppTexture) {

	return D3DXCreateTextureFromFileInMemoryEx(pDevice, pSrcData, SrcDataSize, D3DX_DEFAULT, D3DX_DEFAULT, D3DX_DEFAULT, 0, D3DFMT_UNKNOWN, D3DPOOL_DEFAULT, D3DX_DEFAULT, D3DX_DEFAULT, 0, NULL, NULL, ppTexture);
}

_declspec(naked) void QuestUpdateHook()
{
	_asm
	{
		mov shouldRefreshQuestMenu, 1
		mov dword ptr ds : [0x10762A8], eax
		ret
	}
}

_declspec(naked) void QuestUpdateHook2()
{
	_asm
	{
		mov shouldRefreshQuestMenu, 1
		mov edi, ecx
		mov esi, [edi + 0x10]
		ret
	}
}

void __fastcall SetupMapMenuQuestPane(MapMenu* menu)
{
	auto questList = &menu->questList;
	if (questList->itemCount == 0 || shouldRefreshQuestMenu || g_thePlayer->activeQuest != lastQuest)
	{
		ThisCall(0x664EA0, menu); // MapMenu::SetupQuestPane

		lastQuest = g_thePlayer->activeQuest;
		shouldRefreshQuestMenu = false;
	}
	else
	{
		ThisCall(0x65D9F0, questList, 1); // questList->parent->SetFloat(_enabled);
	}
}

void __cdecl NoteAddedHook(char* dst, char* format, char* noteName)
{
	shouldRefreshNoteMenu = true;
	CdeclCall(0x403A00, dst, format, noteName);
}

void __cdecl NoteRemovedHook(BGSNote* note)
{
	shouldRefreshNoteMenu = true;
	CdeclCall(0x619A00, note);
}

void __fastcall SetupMapMenuNotesPane(MapMenu* menu)
{
	auto notesList = &menu->noteList;
	if (notesList->itemCount == 0 || shouldRefreshNoteMenu)
	{
		shouldRefreshNoteMenu = false;
		ThisCall(0x664000, menu);
	}
	else
	{
		ThisCall(0x65D9F0, notesList, 1); // notesList->parent->SetFloat(_enabled);
	}
}

void __fastcall SetMapQuest(MapMenu* map, TESQuest* quest)
{
	Tile* selectedTile = map->questList.GetSelectedTile();
	Tile* activeQuestTile = map->questList.GetTileFromItem(&g_thePlayer->activeQuest);
	if (activeQuestTile) activeQuestTile->SetFloat(*(UInt32*)0x1076B98, 0);
	if (quest == g_thePlayer->activeQuest)
	{
		g_thePlayer->SetActiveQuest(nullptr);
	}
	else
	{
		g_thePlayer->SetActiveQuest(quest);
		selectedTile->SetFloat(*(UInt32*)0x1076B98, 1);
	}

	PlayGameSound("UIMenuPrevNext");

	lastQuest = g_thePlayer->activeQuest;
}

// eax contains new quest. If the active quest is equal to the new quest, clear it
_declspec(naked) void QuestSelectHook()
{
	_asm
	{
		mov edx, eax
		mov ecx, esi // MapMenu
		push 0x668315 // retnAddr
		jmp SetMapQuest
	}
}

_declspec(naked) bool IsControllerConnected()
{
	_asm
	{
		cmp byte ptr ds : [0x1075CAC] , 1 // isControllerDisabled
		je done
		cmp byte ptr ds : [0x1075B28] , 0 // isControllerConnected
	done :
	    setne al
		ret
	}
}

void __fastcall MapMenuSetNoteSelectedHook(Tile* selectedNoteTile, void* edx, int tileValue, int value, bool bPropagate)
{
	if (!g_bNoteMenuRequireShiftHeld || IsShiftHeld() || IsControllerConnected())
	{
		// don't set the tile "Selected" trait when clicking on the tile
	}
	else
	{
		selectedNoteTile->SetFloat(tileValue, value);
	}
}

void __fastcall MapMenuClickNoteHook(Tile* noteTileRect, void* edx, int tileValue, int value, bool bPropagate)
{
	// do original functionality
	noteTileRect->SetFloat(tileValue, value);

	auto mapMenu = MapMenu::GetSingleton();
	BGSNote* note = mapMenu->currentNote;

	if (note && note->noteType == BGSNote::kText)
	{
		if (!g_bNoteMenuRequireShiftHeld || IsShiftHeld() || IsControllerConnected())
		{
			Tile* textTile = ThisCall<Tile*>(0xBEABD0, noteTileRect, "MM_DataText");
			const char* noteText = textTile->GetValue(kTileValue_string)->str;

			FontTextReplaced escapedText = FontTextReplaced();
			escapedText.GetVariableEscapedText(noteText);

			ShowBookMenu(escapedText.str.CStr());

			note->MarkAsRead();

			// unset the currently selected note in the map menu to allow scrolling to other notes without needing to deselect this one
			mapMenu->currentNote = NULL;
		}
	}
}

namespace FormSorting
{
	enum Mode
	{
		kAlphabetical,
		kTileAlpha,
		kAlphabeticalAndTileAlpha,
	};

	signed int CompareAlphabetically(ListBoxItem<TESForm>* form1, ListBoxItem<TESForm>* form2)
	{
		const char* name1 = form1->object->GetTheName();
		const char* name2 = form2->object->GetTheName();
		return strcmp(name1, name2);
	}

	signed int CompareAlpha(ListBoxItem<TESForm>* form1, ListBoxItem<TESForm>* form2)
	{
		UInt32 tileAlphaID = *(UInt32*)0x1076B94; // mapMenuTrait_TextAlpha

		float tile1Alpha = form1->tile->GetValueFloat(tileAlphaID);
		float tile2Alpha = form2->tile->GetValueFloat(tileAlphaID);
		if (tile1Alpha > tile2Alpha) return -1;
		if (tile1Alpha < tile2Alpha) return 1;

		return 0;
	}

	signed int CompareAlphabeticallyAndAlpha(ListBoxItem<TESForm>* form1, ListBoxItem<TESForm>* form2)
	{
		signed int alphaSort = CompareAlpha(form1, form2);
		if (alphaSort != 0) return alphaSort;

		return CompareAlphabetically(form1, form2);
	}

	void __fastcall SetNoteVisibilityHook(ListBox<TESForm>* noteList, void* edx, void(__cdecl* shouldHideNote)(TESForm*))
	{
		ThisCall(0x662FB0, noteList, shouldHideNote);

		auto SortingFunction = CompareAlphabetically;
		switch (g_iNoteSortingMode)
		{
		case kTileAlpha:
			SortingFunction = CompareAlpha;
			break;
		case kAlphabeticalAndTileAlpha:
			SortingFunction = CompareAlphabeticallyAndAlpha;
			break;
		}
		noteList->Sort(SortingFunction);
	}
}

void __fastcall ReadBookSkillToHighMessage(ActorValueCode av)
{
	char buf[MAX_PATH];
	char* skillName = CdeclCall<char*>(0x5A2840, av);
	sprintf_s(buf, MAX_PATH, "Your %s skill is already at 100", skillName);
	QueueUIMessage(buf, eEmotion::happy, nullptr, nullptr, 1.0F);
}

_declspec(naked) void BookUseCheckLevelHook()
{
	static const UInt32 readBookAddr = 0x4B6374;
	static const UInt32 noReadAddr = 0x4B641E;
	_asm
	{
		cmp eax, 100
		jl readBook
		mov ecx, esi
		call ReadBookSkillToHighMessage
		jmp noReadAddr
		readBook :
		jmp readBookAddr
	}
}

bool __fastcall MousewheelChangeCameraHeightHook(PlayerCharacter* pc)
{
	if (OSInputGlobals::GetSingleton()->GetControlState(TogglePOV, isHeld))
	{
		return ThisCall<bool>(0x774B50, pc);
	}
	return true;
}

void __cdecl InventoryCompareWeaponStats(char* dst, size_t len, char* format, int damage)
{
	sprintf(dst, format, damage);

	int equippedDamage = round(GetPlayerWeaponDamage());

	if (equippedDamage && equippedDamage != damage)
	{
		strcat(dst, damage > equippedDamage ? "+" : "-");
	}
}

void __fastcall InventoryCompareArmorStats(TESObjectARMO* armor, void* edx, char* dst, size_t len, char* format, int damageResistance)
{
	UInt32 partsMask = armor->bipedModel.partMask;

	// determine which slots the armor parts take up, then sum up the DR of the equipped slots and compare
	ExtraContainerChanges* xChanges = GetExtraType(g_thePlayer->extraDataList, ContainerChanges);
	ListNode<ContChangesEntry>* traverse = xChanges->data->objList->Head();
	ContChangesEntry* entry;
	TESForm* item;
	ExtraDataList* xDataList;
	float sumDR = 0;
	do
	{
		if (!(entry = traverse->data) || !entry->extendData) continue;
		item = entry->type;
		if IS_TYPE(item, TESObjectARMO)
		{
			TESObjectARMO* armor = (TESObjectARMO*)item;
			if ((partsMask & armor->bipedModel.partMask))
			{
				if (xDataList = entry->GetEquippedExtra())
				{
					float condition = entry->GetItemHealthPerc() / 100.0F;
					float itemDR = ScaleArmorDTDRByCondition(armor->armorRating, condition) / 100.0F;
					
					sumDR += itemDR;
				}
			}
		}
	} while (traverse = traverse->next);

	sprintf(dst, format, damageResistance);
	int equippedDR = round(sumDR);
	if (equippedDR != damageResistance)
	{
		strcat(dst, damageResistance > equippedDR ? "+" : "-");
	}
}

_declspec(naked) void __cdecl InventoryCompareArmorStatsHook(char* dst, size_t len, char* format, int damageResistance)
{
	_asm
	{
		mov ecx, esi
		jmp InventoryCompareArmorStats
	}
}


bool SetRegionLocationText(const char* src)
{
	static const UInt32 holdTileValue = Tile::TraitNameToID("_Hold");
	Tile* regionText = (Tile*)HUDMainMenu::GetSingleton()->regionLocation_JustifyLeftText064;
	if (src
		&& (regionText->GetValueFloat(kTileValue_alpha) == 0.0F)
		&& ThisCall<bool>(0xBEACA0, regionText, kTileValue_alpha)) // Tile::IsNotInGradualSetFloat
	{
		regionText->SetString(kTileValue_string, src, true);
		regionText->SetFloat(holdTileValue, 1.0, true);
		return true;
	}
	return false;
}

ExtraMapMarker::MarkerData* lastMarker;

char* queuedRegionLocationText = nullptr;
void RegionLocationTrySetTextCallback()
{
	if (queuedRegionLocationText && SetRegionLocationText(queuedRegionLocationText))
	{
		GameHeapFree(queuedRegionLocationText);
		queuedRegionLocationText = nullptr;
	}
}

void QueueRegionLocationText(char* text)
{
	if (queuedRegionLocationText) GameHeapFree(queuedRegionLocationText);

	queuedRegionLocationText = (char*)GameHeapAlloc(strlen(text) + 1);
	strcpy(queuedRegionLocationText, text);
}


void __cdecl HUDMainMenuSetRegionLocationTextHook()
{
	char buf[MAX_PATH];

	StdCall(0x6D5D20, buf); // PlayerCharacter__GetCurrentCellOrRegionName

	if (!*buf) return;

	bool wasSuccessful = SetRegionLocationText(buf);
	if (!wasSuccessful) QueueRegionLocationText(buf);
	lastMarker = nullptr;
}


bool __fastcall IsMarkerVisibleWrapper(ExtraMapMarker::MarkerData* marker)
{

	bool isVisible = marker->flags & ExtraMapMarker::kFlag_Visible;
	bool canTravel = marker->flags & ExtraMapMarker::kFlag_CanTravel;
	if (isVisible && canTravel)
	{
		if (marker != lastMarker)
		{
			const char* locationName = marker->fullName.name.CStr();
			bool wasSuccessful = SetRegionLocationText(locationName);
			if (wasSuccessful)
			{
				lastMarker = marker;
			}
		}
	}
	else
	{
		// don't show the region name if just discovering a location
		lastMarker = marker;
	}

	return isVisible;
}

bool __fastcall IsItemTypeWeightless(TESForm& form)
{
	switch (form.typeID)
	{
		case kFormType_Armor:
		case kFormType_Clothing:
			return g_bWeightlessArmor;

		case kFormType_Weapon:
			return g_bWeightlessWeapons;

		case kFormType_AlchemyItem:
			return g_bWeightlessAid;

		case kFormType_Key:
		case kFormType_Misc:
		case kFormType_ConstructibleObject:
			return g_bWeightlessMisc;
	}
	return false;
}

_declspec(naked) void HUDComputeIndividualItemWeightHook()
{
	static const UInt32 retnAddr = 0x47CBCA;
	_asm
	{
		jne weightless
		mov ecx, [esi + 0x8] // entry->type
		call IsItemTypeWeightless
		test al, al
		jne weightless
		jmp retnAddr

	weightless:
		fldz
		pop esi
		pop ecx
		ret 0xC
	}
}

_declspec(naked) void InventoryNullSelectionCrashFix()
{
	static const UInt32 retnAddr = 0x6542BE;
	_asm
	{
		mov eax, dword ptr ds : [0x01076864] // g_inventoryMenuSelection
		test eax, eax
		je skipTransferItems
		jmp retnAddr

	skipTransferItems:
		pop ebx
		add esp, 0xC
		ret
	}
}

bool ProjectileSupportsCooking(BGSProjectile* projectile, TESObjectWEAP* weap)
{
	if (weap)
	{
		if (weap->attackAnim == TESObjectWEAP::eAttackAnim_AttackThrow2) return false;
		if (weap->eWeaponType < TESObjectWEAP::kWeapType_OneHandGrenade) return false;
	}

	return projectile && projectile->projFlags & (BGSProjectile::kFlags_AltTrigger) && (projectile->projFlags & BGSProjectile::kFlags_Explosion) && projectile->altProximity <= 0;
}

void __fastcall CreateProjectileSetDetonationTime(BGSProjectile* baseProjectile, Projectile* projectile)
{
	projectile->detonationTime = baseProjectile->altTimer;

	if (projectile->sourceRef == g_thePlayer)
	{
		if (IsVATSKillCamActive() || !ProjectileSupportsCooking(baseProjectile, projectile->sourceWeap)) return;

		// set the detonation time, bounded by g_fMinGrenadeTimer (or the projectile's detonation timer if that is lower)
		float newTimer = projectile->detonationTime - g_thePlayer->timeGrenadeHeld;
		if (newTimer <= 0 && g_bOvercookedGrenadesExplode)
		{
			projectile->detonationTime = newTimer;
		}
		else
		{
			projectile->detonationTime = max(min(projectile->detonationTime, g_fMinGrenadeTimer), newTimer);
		}
	}
}

_declspec(naked) void CreateProjectileSetDetonationTimeHook()
{
	static const UInt32 retnAddr = 0x7CDC83;
	_asm
	{
		push edx // result in dl is required later
		mov edx, esi
		call CreateProjectileSetDetonationTime
		pop edx
		jmp retnAddr
	}
}

void HandleGrenadeTimerSound(BGSProjectile* projectile, PlayerCharacter* pc, float timeBefore)
{
	// don't play a sound for the first 200ms of holding a grenade
	if (pc->timeGrenadeHeld < 0.2) return;

	if (g_bGrenadeTimerCountdown)
	{
		float projectileTimer = projectile->altTimer;

		// floor and compare the time remaining to determine when the second changed
		int previousTimeRemaining = projectileTimer - timeBefore;
		int timeRemaining = projectileTimer - pc->timeGrenadeHeld;
		bool hasSecondChanged = timeRemaining < previousTimeRemaining;

		// count down the last 3 seconds
		if (hasSecondChanged && timeRemaining < 3)
		{
			if (timeRemaining <= 0)
			{
				if (timeRemaining == 0)
				{
					Sound soundAlt(g_sCookableGrenadesPlaySoundNameAlt, BSAudioManager::kAudioFlags_2D | BSAudioManager::kAudioFlags20 | BSAudioManager::kAudioFlags100);
					soundAlt.Play();
				}
			}
			else
			{
				Sound sound(g_sCookableGrenadesPlaySoundName, BSAudioManager::kAudioFlags_2D | BSAudioManager::kAudioFlags20 | BSAudioManager::kAudioFlags100);
				sound.Play();
			}
		}
	}
	else
	{
		// if the second has changed
		if ((int)pc->timeGrenadeHeld > (int)timeBefore)
		{
			Sound sound(g_sCookableGrenadesPlaySoundName, BSAudioManager::kAudioFlags_2D | BSAudioManager::kAudioFlags20 | BSAudioManager::kAudioFlags100);
			sound.Play();
		}
	}
}

void HandleOvercookedGrenadesExplode(BGSProjectile* projectile, PlayerCharacter* pc)
{
	if (projectile->altTimer <= pc->timeGrenadeHeld)
	{
		PreventNextFrameFiringAnim();
	}
}

void __fastcall IncreaseGrenadeHeldTimer(TESObjectWEAP* weap, PlayerCharacter* pc, float secondsPassed)
{
	float lastTimeHeld = pc->timeGrenadeHeld;
	pc->timeGrenadeHeld += secondsPassed;

	if (!weap) return;

	BGSProjectile* projectile = weap->projectile;
	if (!ProjectileSupportsCooking(projectile, weap)) return;

	if (g_bCookableGrenadesPlaySound)
	{
		HandleGrenadeTimerSound(projectile, pc, lastTimeHeld);
	}

	if (g_bOvercookedGrenadesExplode)
	{
		HandleOvercookedGrenadesExplode(projectile, pc);
	}
}

_declspec(naked) void IncreaseGrenadeTimerHook()
{
	_asm
	{
		mov ecx, ebp // weapon
		mov edx, esi // player
		push dword ptr ss : [esp + 0x20] // secondsPassed
		push 0x77CEE1 // retnAddr
		jmp IncreaseGrenadeHeldTimer
	}
}

bool __fastcall ThrowGrenadeShouldScaleDistance(TESObjectWEAP* weap, Projectile* projectile)
{
	if (weap->eWeaponType < TESObjectWEAP::kWeapType_OneHandGrenade) return false;
	return !ProjectileSupportsCooking((BGSProjectile*)projectile->baseForm, weap);
}

_declspec(naked) bool __fastcall ThrowGrenadeShouldScaleDistanceHook(TESObjectWEAP* weap)
{
	static const UInt32 scaleDistanceAddr = 0x7CA073;
	static const UInt32 skipAddr = 0x7CA0A7;
	_asm
	{
		mov ecx, ebx // weap
		mov edx, esi // projectile
		call ThrowGrenadeShouldScaleDistance
		test al, al
		jne scale
		jmp skipAddr

	scale:
		mov eax, g_thePlayer
		jmp scaleDistanceAddr
	}
}

void __fastcall LevelUpMenuMousewheel(Menu* menu, void* edx, int id, Tile* tile)
{
	if (InterfaceManager::GetSingleton()->mouseWheel > 0)
	{
		menu->HandleSpecialKeyInput(MenuSpecialKeyboardInputCode::kRightArrow, NULL);
	}
	else
	{
		menu->HandleSpecialKeyInput(MenuSpecialKeyboardInputCode::kLeftArrow, NULL);
	}
}

_declspec(naked) void OnStopHolotapeHook()
{
	static const UInt32 noStopSoundAddr = 0x6678ED;
	_asm
	{
		cmp byte ptr ss : [esp + 0x16], 1 // isSoundOrVoice
		jne noStop
	stopSound:
		mov ecx, esi
		push 0x6678E9
		mov eax, 0x6649E0
		jmp eax

	noStop:
		jmp noStopSoundAddr
	}
}


_declspec(naked) void HUDCheckIsMarkerVisible()
{
	static const UInt32 showAddr = 0x64C57F;
	static const UInt32 noShowAddr = 0x64C737;
	_asm
	{
		jne show
		mov eax, [esi] // ExtraMapMarkerData
		test byte ptr [eax + 0xC], 1
		je noShow
		xor eax, eax // clear the zero flag, so the je at the return address will jump
	show:
		mov esi, [ebp + 8]
		lea eax, [ebp + 8]
		jmp showAddr
	noShow :
	    mov esi, [ebp + 8]
		lea eax, [ebp + 8]
		jmp noShowAddr
	}
}


int __fastcall OpenStartMenuIfNotPaused(OSInputGlobals* inputGlobals, void* edx, ControlCode key, KeyState state)
{
	// add a 2 call delay to prevent visual bugs if the player hadn't yet been moved to their save position, or if a message menu was shown
	static int frameDelay = 2;
	if (frameDelay--)
	{
		return false;
	}

	frameDelay = 2;

	// restore the overwritten call
	WriteRelCall(0x628D41, 0xBE97A0);

	// set the pause menu to open if the game isn't already in a menu
	if (InterfaceManager::GetSingleton()->currentMode == 1)
	{
		return true;
	}
	return false;
}

_declspec(naked) void hookCompanionVats()
{
	static const UInt32 skipAddr = 0x69409F;
	static const UInt32 retnAddr = 0x693BD0;
	_asm
	{
		jne skip
		mov ecx, [esi] // compassTarget->actor
		cmp byte ptr [ecx + 0x181], 1 // isTeammate
		je skip
		jmp retnAddr

	skip:
		jmp skipAddr
	}
}

_declspec(naked) void RefGetWorldspaceHook()
{
	_asm
	{
		test eax, eax
		jne done
		mov ecx, g_thePlayer
		mov eax, 0x4E8880 // TESObjectREFR::GetWorldspace
		call eax
		test eax, eax
		jne done
		mov ecx, g_thePlayer
		mov eax, [ecx + 0x3C] // g_theplayer->parentCell

	done:
		mov ecx, [eax + 0xC]
		push ecx
		lea ecx, ss : [esp + 0x3C]
		push 0x6D37F9
		mov eax, 0x6D6D10 // BGSLoadFormBuffer__Header__BuildEncodeID
		jmp eax
	}
}


bool __fastcall ShouldQueueAttack(AnimData* animData)
{
	auto weapSequence = animData->animSequence[BSAnimGroupSequence::kSequence_Weapon];
	auto currentAnimProgress = weapSequence->lastScaledTime;
	auto animTime = (weapSequence->endKeyTime - weapSequence->beginKeyTime) / weapSequence->frequency;

	return (animTime - currentAnimProgress) < 0.7;
}

__declspec(naked) void ShouldQueueAttackHook()
{
	static const UInt32 retnAddr = 0x77CD47;
	_asm
	{
		jg done
		je queue
		mov ecx, ebx // animData
		call ShouldQueueAttack
		test al, al
		je done
	queue:
		mov dword ptr ds : [0x107BA5C], 1 // isAttackQueued
	done:
		jmp retnAddr
	}
}

__declspec(naked) void ShouldPreventFireAnimHook()
{
	_asm
	{
		cmp esi, g_thePlayer
		je player
		mov ecx, 1
		mov eax, 0x70722A
		jmp eax
	player:
		mov eax, 0x707316
		jmp eax
	}
}

void InitGameSettings()
{
	CdeclCall(0x5519A0);

	// read gamesettings from [GameSettings] section and .ini files
	ProcessCustomGamesettings();
}

void __fastcall OnMissingMastersHook(ModInfo* mod, void* edx, int missingMasterIndex)
{
	char missingMasters[0x1000];
	sprintf(missingMasters, "%s is missing required files:\r\n", mod->name);

	for (UInt32 i = 0, numRefMods = mod->numRefMods; i < numRefMods; ++i)
	{
		if (!mod->refModInfo[i])
		{
			const char* missingName = mod->refModNames.GetNthItem(i);
			if (missingName)
			{
				sprintf(missingMasters, "%s\r\n- %s", missingMasters, missingName);
			}
		}
	}

	MessageBoxA(nullptr, missingMasters, "Fatal Error: Missing Masters", MB_ICONERROR);
	TerminateProcess(GetCurrentProcess(), 0);
}

void PrintAndClearQueuedConsoleMessages()
{
	for (auto iter = queuedConsoleMessages.Begin(); !iter.End(); ++iter)
	{
		Console_Print("%s", iter.Get());
	}

	queuedConsoleMessages.DeleteAll();
}