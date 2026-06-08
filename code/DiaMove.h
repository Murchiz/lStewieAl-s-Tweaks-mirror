#pragma once
namespace Matrix33
{
	static void Mul(const float* a, const float* b, float* out)
	{
		for (int i = 0; i < 3; i++)
		{
			for (int j = 0; j < 3; j++)
			{
				out[3 * i + j] = a[3 * i] * b[j] + a[3 * i + 1] * b[j + 3] + a[3 * i + 2] * b[j + 6];
			}
		}
	}

	static void RotateFromEulerAnglesXYZ(float* out, float x, float y, float z)
	{
		float sx = sin(x), cx = cos(x), sy = sin(y), cy = cos(y), sz = sin(z), cz = cos(z);
		out[0] = cy * cz;
		out[1] = -cy * sz;
		out[2] = sy;
		out[3] = cx * sz + sx * sy * cz;
		out[4] = cx * cz - sx * sy * sz;
		out[5] = -sx * cy;
		out[6] = sx * sz - cx * sy * cz;
		out[7] = sx * cz + cx * sy * sz;
		out[8] = cx * cy;
	}

	static float Determinant(const float* in)
	{
		return	in[0] * (in[4] * in[8] - in[5] * in[7]) -
			in[1] * (in[3] * in[8] - in[5] * in[6]) +
			in[2] * (in[3] * in[7] - in[4] * in[6]);
	}

	static void Inverse(const float* i, float* out)
	{
		float d = Determinant(i);
		out[0] = (i[4] * i[8] - i[5] * i[7]) / d;
		out[1] = (i[2] * i[7] - i[1] * i[8]) / d;
		out[2] = (i[1] * i[5] - i[2] * i[4]) / d;
		out[3] = (i[5] * i[6] - i[3] * i[8]) / d;
		out[4] = (i[0] * i[8] - i[2] * i[6]) / d;
		out[5] = (i[2] * i[3] - i[0] * i[5]) / d;
		out[6] = (i[3] * i[7] - i[4] * i[6]) / d;
		out[7] = (i[1] * i[6] - i[0] * i[7]) / d;
		out[8] = (i[0] * i[4] - i[1] * i[3]) / d;
	}
}

namespace DiaMove
{
	UInt32 originalAnimDataFunction;

	/* coordinate base on root node @x,y,z radians */
	static void RotateNodeRoot(NiAVObject* root, NiAVObject* node, float x, float y, float z)
	{
		if (!root || !node || !node->m_parent) return;

		NiAVObject* parent = node->m_parent;
		node->UpdateTransform(0);

		NiMatrix33 rootWorldRotMatInv;
		NiMatrix33 tNodeRootRotMat;
		NiMatrix33 nodeRootRotMat;

		Matrix33::Inverse(&root->m_worldRotate.cr[0][0], &rootWorldRotMatInv.cr[0][0]);
		Matrix33::Mul(&rootWorldRotMatInv.cr[0][0], &node->m_worldRotate.cr[0][0], &nodeRootRotMat.cr[0][0]);
		Matrix33::RotateFromEulerAnglesXYZ(&rootWorldRotMatInv.cr[0][0], x, y, z);

		Matrix33::Mul(&rootWorldRotMatInv.cr[0][0], &nodeRootRotMat.cr[0][0], &tNodeRootRotMat.cr[0][0]);
		Matrix33::Mul(&root->m_worldRotate.cr[0][0], &tNodeRootRotMat.cr[0][0], &nodeRootRotMat.cr[0][0]);
		Matrix33::Inverse(&parent->m_worldRotate.cr[0][0], &rootWorldRotMatInv.cr[0][0]);
		Matrix33::Mul(&rootWorldRotMatInv.cr[0][0], &nodeRootRotMat.cr[0][0], &node->m_localRotate.cr[0][0]);
	}

	void __fastcall AnimDataFunctionHook(AnimData* animData)
	{
		static UInt32 lastMoveFlags;
		static float g_aimAngle;
		static float g_preAngle;
		static float g_turnSpeed = 1.5F;

		static const bool g_enableECCompatible = true;
		static const bool g_enable1stSkeRot = false;

		if (InterfaceManager::GetSingleton()->currentMode == InterfaceManager::kGameMode && animData->actor == g_thePlayer)
		{
			PlayerCharacter* actor = (PlayerCharacter*)animData->actor;
			PlayerMover* playerMover = (PlayerMover*)actor->actorMover;
			UInt32 moveFlags = playerMover->pcMovementFlags;

			if (moveFlags != lastMoveFlags)
			{
				if (moveFlags & (MovementFlags::kForward | MovementFlags::kBackward))
				{
					if ((moveFlags & MovementFlags::kLeft)) g_aimAngle = 45.0F;
					if ((moveFlags & MovementFlags::kRight)) g_aimAngle = -45.0F;
				}
				else
				{
					g_aimAngle = 0;
				}
			}
			lastMoveFlags = moveFlags;

			if (g_aimAngle - g_preAngle > g_turnSpeed)
			{
				g_preAngle += g_turnSpeed * 2;
			}
			else if (g_preAngle - g_aimAngle > g_turnSpeed)
			{
				g_preAngle -= g_turnSpeed * 2;
			}
			else
			{
				g_preAngle = g_aimAngle;
			}

			NiNode* rootNode = actor->GetNiNode();
			NiAVObject* pelNode = GetSubNodeByName(rootNode, "Bip01 Pelvis");
			NiAVObject* spineNode1 = GetSubNodeByName(rootNode, "Bip01 Spine1");
			NiAVObject* spineNode2 = GetSubNodeByName(rootNode, "Bip01 Spine2");
			NiAVObject* headNode = GetSubNodeByName(rootNode, "Bip01 Head");

			if (g_preAngle)
			{
				NiAVObject* spineNode1_1st = NULL;

				float angle1st = g_preAngle;
				if (g_enableECCompatible) angle1st *= 0.6f;
				if (g_enable1stSkeRot)
				{
					spineNode1_1st = GetSubNodeByName(actor->playerNode, "Bip01 Spine1");
				}
				RotateNodeRoot(rootNode, pelNode, 0, 0, g_preAngle * kDblPId180);

				if (moveFlags & kSwimming)
				{
					RotateNodeRoot(actor->playerNode, spineNode1_1st, 0, 0, angle1st * kDblPId180);
				}
				else
				{
					HighProcess* process = (HighProcess*)actor->highProcess;
					auto contChanges = (ExtraContainerChanges::EntryData*)process->GetWeaponInfo();
					if ((process->IsAiming() || (process->IsWeaponOut() && ((TESObjectWEAP*)contChanges->type)->IsMeleeWeapon())))
					{
						RotateNodeRoot(rootNode, spineNode1, 0, 0, -0.5f * g_preAngle * kDblPId180);
						RotateNodeRoot(rootNode, spineNode2, 0, 0, -0.5f * g_preAngle * kDblPId180);
					}
					else
					{
						RotateNodeRoot(rootNode, spineNode1, 0, 0, 0.5f * g_preAngle * kDblPId180);
						RotateNodeRoot(actor->playerNode, spineNode1_1st, 0, 0, 0.5f * angle1st * kDblPId180);
					}
				}
			}

		}
		ThisCall(originalAnimDataFunction, animData);
	}

	void InitHooks()
	{
		// in deferred init for Enhanced Camera compatabilty
		originalAnimDataFunction = DetourRelCall(0x70D95F, UInt32(AnimDataFunctionHook));
	}
}