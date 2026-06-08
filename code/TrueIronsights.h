#pragma once

namespace SmoothIronsightCamera
{
	NiNode* ironSightsNode = nullptr;

	typedef double (*EasingFunction)(double);
	namespace EasingFunctions
	{
		double None(double x)
		{
			return x;
		}

		double OutSine(double x)
		{
			return dSin(x * kDblPId2);
		}

		double InOutCirc(double t)
		{
			if (t < 0.5)
			{
				return (1 - dSqrt(-2 * t + 1)) * 0.5;
			}
			return (1 + dSqrt(2 * t - 1)) * 0.5;
		}

		double InOutSine(double t)
		{
			return 0.5 * (1 + dSin(kDblPI * (t - 0.5)));
		}

		double OutCirc(double t)
		{
			return dSqrt(t);
		}

		double OutQuart(double t)
		{
			t = (--t) * t;
			return 1 - t * t;
		}

		double InOutQuart(double t)
		{
			if (t < 0.5)
			{
				t *= t;
				return 8 * t * t;
			}
			t = (--t) * t;
			return 1 - 8 * t * t;
		}

		enum
		{
			kNone = 0,
			kOutSine,
			kOutCirc,
			kInOutSine,
			kInOutCirc,
			kOutQuart,
			kInOutQuart
		};

		EasingFunction Get(int index)
		{
			switch (index)
			{
			case kOutSine:
				return OutSine;

			case kOutCirc:
				return OutCirc;

			case kInOutSine:
				return InOutSine;

			case kInOutCirc:
				return InOutCirc;

			case kOutQuart:
				return OutQuart;

			case kInOutQuart:
				return InOutQuart;

			case kNone:
			default:
				return None;
			}
		}
	}

	EasingFunction ease = EasingFunctions::OutSine;
	void __fastcall HandleSightingNode(NiNode* playerNode, OSGlobals* globals, void* a2)
	{
		static double aimProgress = 0.0F;

		if (!IsVATSKillCamActive() &&
			g_thePlayer->highProcess->IsWeaponOut() &&
			!InterfaceManager::GetSingleton()->pipBoyMode &&
			!g_thePlayer->IsInReloadAnim())
		{
			auto cam = (NiAVObject*)globals->cameraA0;
			NiVector3& worldTranslation = playerNode->m_worldTranslate;

			if (ironSightsNode)
			{
				NiVector3 newTranslate;
				NiVector3& ISTranslate = ironSightsNode->m_worldTranslate;
				NiVector3& camera1stTranslate = (*g_niCamera1stNode)->m_worldTranslate;

				if (aimProgress != 1.0F)
				{
					aimProgress = min(1.0F, aimProgress + (g_fSmootherIronsightsLerpRate * *fAnimTimePassed));
					newTranslate.Lerp(camera1stTranslate, ISTranslate, ease(aimProgress));
				}
				else
				{
					newTranslate = ISTranslate;
				}

				newTranslate -= worldTranslation;

				// set the new camera location
				cam->m_worldTranslate = newTranslate;
			}
			else
			{
				if (aimProgress > 0.0F)
				{
					NiNode* ironSightsNode = GetSubNodeByName(playerNode, "##SightingNode");
					if (ironSightsNode)
					{
						NiVector3 newTranslate;
						NiVector3& ISTranslate = ironSightsNode->m_worldTranslate;
						NiVector3& camera1stTranslate = (*g_niCamera1stNode)->m_worldTranslate;

						aimProgress = max(0.0F, aimProgress - (g_fSmootherIronsightsLerpRate * *fAnimTimePassed));
						newTranslate.Lerp(camera1stTranslate, ISTranslate, ease(aimProgress));

						newTranslate -= worldTranslation;

						// set the new camera location
						cam->m_worldTranslate = newTranslate;
					}
					else
					{
						aimProgress = 0.0F;
					}
				}
			}
		}
		else
		{
			aimProgress = 0.0F;
		}
		ThisCall(0x8264C0, playerNode, a2);
	}
	
	_declspec(naked) void OnActorAimChange()
	{
		static char* sightNodeName = "##SightingNode";
		// esi contains actor
		_asm
		{
			xor eax, eax
			cmp esi, g_thePlayer
			jne nonPlayer
			cmp [esp + 0x10], al // isAiming, 0
			je nonAiming
			push 1
			push sightNodeName
			push dword ptr ds : [esi + 0x5F0] // playerNode
			mov eax, 0xAAB350
			call eax
			add esp, 0xC
		nonAiming:
			mov ironSightsNode, eax
		nonPlayer:
			mov ecx, [esi + 0x60] // actor->baseProcess
			mov eax, [ecx]
			ret
		}
	}

	_declspec(naked) void PostSetCameraTranslationHook()
	{
		_asm
		{
			mov edx, ebx
			jmp HandleSightingNode
		}
	}

	void __fastcall SetCrosshairHUDVisiblity(HUDMainMenu* menu, UInt32 visibilityOverrides)
	{
		menu->visibilityFlags &= visibilityOverrides;
		if (ironSightsNode && !g_thePlayer->isThirdPerson)
		{
			menu->visibilityFlags &= ~0x40;
		}
	}

	_declspec(naked) void SetCrosshairHUDVisiblityHook()
	{
		_asm
		{
			mov ecx, eax
			jmp SetCrosshairHUDVisiblity
		}
	}

	void InitHooks()
	{
		// Actor::AimWeapon - set player sighting node
		WriteRelCall(0x70352D, UInt32(OnActorAimChange));

		WriteRelCall(0x6E68B4, UInt32(PostSetCameraTranslationHook));

		if (!g_bIronsightsKeepCrosshair)
		{
			WriteRelCall(0x64E142, UInt32(SetCrosshairHUDVisiblityHook));
			SafeWrite8(0x64E142 + 5, 0x90);
		}
		
		ease = EasingFunctions::Get(g_iIronsightsCameraEasingFunction);
	}
}