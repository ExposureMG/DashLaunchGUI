#include <xtl.h>
#include <stdio.h>
#include "Nand.h"
#include "updSvr.h"
#include "XboxUtil.h"
#include "Resource.h"
#include "patchinfo.h"
#include "logging.h"

#define DEVICE_FLASH	"\\Device\\Flash"

static WCHAR* consoleModel[] = {
	L"Xenon",
	L"Zephyr",
	L"Falcon",
	L"Jasper",
	L"Trinity",
	L"Corona",
	L"Winchester",
	L"Unknown"
};

static WCHAR consoleJtag[] = L"JTAG";
static WCHAR consoleGlitch[] = L"Glitch";
static WCHAR consoleGlitch2[] = L"Glitch2";
static WCHAR consoleGlitch2m[] = L"Glitch2m";

static CHAR * PatchNames[] = {
	"xenon",
	"zephyr",
	"falcon",
	"jasper",
	"trinity",
	"corona",
	"winchester",
	"Unknown"
};

Nand::Nand()
{
	w_IsJtag = FALSE;
	w_PatchesNeeded = FALSE;
	w_ConsoleType = BL_TYPE_UNKNOWN;
	w_patchFileData = NULL;
	w_currPatchData = NULL;
	HRESULT hr = XboxUtil::GetInstance().MountPath("target:", "\\Device\\Flash\\");
}

//Nand::~Nand()
//{
//	if(w_patchFileData != NULL)
//		delete [] w_patchFileData;
//	if(w_currPatchData != NULL)
//		delete [] w_currPatchData;
//}

PWCHAR Nand::GetFlashModelWchar(VOID)
{
	return consoleModel[w_ConsoleType];
}

PWCHAR Nand::GetHardwareModelWchar(VOID)
{
	return consoleModel[((XboxHardwareInfo->Flags >>28)&0xF)];
}

PWCHAR Nand::GetFlashTypeWchar(VOID)
{
	if(w_IsJtag)
		return consoleJtag;
	else
	{
		if(w_IsGlitch2)
		{
			if(w_IsGlitch2m)
				return consoleGlitch2m;
			else
				return consoleGlitch2;
		}
		else if(w_IsGlitch2m)
			return consoleGlitch2m;
		else
			return consoleGlitch;
	}
}

VOID Nand::Init()
{
	DWORD tmask;
	BLDR_HEADER cbHdr;
	ZeroMemory(&cbHdr, sizeof(BLDR_HEADER));
	w_IsJtag = FALSE;
	w_IsGlitch2 = FALSE;
	w_IsGlitch2m = FALSE;
	w_embedMask = 0;

	tmask = Updsvr::GetInstance().getConType();
	if(tmask != 0)
	{
		w_ConsoleType = tmask&0xF;

		if((tmask&PATCH_TYPE_MASK) == PATCH_MASK_GLITCH) // fat glitch
		{
			w_embedMask = PATCH_MASK_GLITCH;
		}
		else // all others
		{
			w_embedMask = tmask;
			if(w_embedMask&PATCH_MASK_JTAG)
				w_IsJtag = TRUE;
			if(w_embedMask&PATCH_MASK_GLITCH2)
				w_IsGlitch2 = TRUE;
			if(w_embedMask&PATCH_MASK_GLITCH2MFG)
				w_IsGlitch2m = TRUE;
		}
		w_PatchInfo = TRUE;
		lDbgPrint("mask 0x%08x type: %S JTAG: %s GLITCH2: %s mfg: %s\n", w_embedMask, consoleModel[w_ConsoleType], w_IsJtag ? "yes":"no", w_IsGlitch2 ? "yes":"no", w_IsGlitch2m ? "yes":"no");
		SetPatchNames();
		CheckPatches();
	}
}

NTSTATUS Nand::DoWriteFlashFile(BYTE* buffer, char* fileName, DWORD len)
{
	lDbgPrint("Nand::DoWriteFlashFile BLOCKED - NAND write access is disabled.\n");
	return (NTSTATUS)0xC0000022L; // STATUS_ACCESS_DENIED
}

// this is doing it the hard way, regular CreateFile and WriteFile work so long as you
// write in multiples of 0x4000 bytes until the last file chunk
NTSTATUS Nand::WriteFileToFlash(BYTE* buffer, char* fileName, DWORD len)
{
	lDbgPrint("Nand::WriteFileToFlash BLOCKED - NAND write access is disabled.\n");
	return (NTSTATUS)0xC0000022L; // STATUS_ACCESS_DENIED
}

NTSTATUS Nand::DeleteFileFlash(char* fileName)
{
	lDbgPrint("Nand::DeleteFileFlash BLOCKED - NAND write access is disabled.\n");
	return (NTSTATUS)0xC0000022L; // STATUS_ACCESS_DENIED
}

BOOL Nand::Uninstall(VOID)
{
	lDbgPrint("Nand::Uninstall BLOCKED - NAND write access is disabled.\n");
	return FALSE;
}

BOOL Nand::WriteLhelperToFlash(VOID)
{
	lDbgPrint("Nand::WriteLhelperToFlash BLOCKED - NAND write access is disabled.\n");
	return FALSE;
}

BOOL Nand::WriteLaunchToFlash(VOID)
{
	lDbgPrint("Nand::WriteLaunchToFlash BLOCKED - NAND write access is disabled.\n");
	return FALSE;
}

BOOL Nand::UpdateLaunchXex(VOID)
{
	lDbgPrint("Nand::UpdateLaunchXex BLOCKED - NAND write access is disabled.\n");
	return FALSE;
}

VOID Nand::SetPatchNames(VOID)
{
	if(w_IsJtag)
		sprintf_s(extPatchName, "Game:\\%d\\patches_%s.bin", XboxKrnlVersion->Build, PatchNames[w_ConsoleType]);
	else
	{
		if(w_embedMask == PATCH_MASK_GLITCH)
			sprintf_s(extPatchName, "Game:\\%d\\patches_fat.bin", XboxKrnlVersion->Build);
		else
		{
			if(w_IsGlitch2m)
				sprintf_s(extPatchName, "Game:\\%d\\patches_g2m%s.bin", XboxKrnlVersion->Build, PatchNames[w_ConsoleType]);
			else
				sprintf_s(extPatchName, "Game:\\%d\\patches_g2%s.bin", XboxKrnlVersion->Build, PatchNames[w_ConsoleType]);
		}
	}
	sprintf_s(embedPatchName, "p%d", XboxKrnlVersion->Build); // jtag
	lDbgPrint("embed name  : %s\n", embedPatchName);
	lDbgPrint("ext name    : %s\n", extPatchName);
}

VOID Nand::CheckPatches(VOID)
{
	w_PatchesNeeded = FALSE;
// 	lDbgPrint("Nand::CheckPatches\n");
	if(w_PatchInfo)
	{
		w_patchFileData = XboxUtil::GetInstance().ReadFileToBuf(extPatchName, &w_patchFileSize);
// 		lDbgPrint("w_patchFileData %08x\n", w_patchFileData);
		if((w_patchFileData == NULL)||(w_patchFileSize == 0))// check for external patches
		{
			PVOID data;
			DWORD size;
			if(Resource::GetInstance().GetEmbeddedFile(embedPatchName, &data, &size))
			{
				DWORD i;
				PBYTE pbData = (PBYTE)data;
				PPATCHINFO_HEADER head = (PPATCHINFO_HEADER)data;
				pbData += head->headerSize;
// 				lDbgPrint("embedded patches contain %d patch sets, scanning for type 0x%08x\n", head->numEntries, w_embedMask);
				for(i = 0; i < head->numEntries; i++)
				{
					if(head->inf[i].consoleType == w_embedMask)
					{
// 						lDbgPrint("patches found at entry %d, offset 0x%x size 0x%x\n", i, head->inf[i].offset, head->inf[i].size);
						w_patchFileData = &pbData[head->inf[i].offset];
						w_patchFileSize = head->inf[i].size;
						i = head->numEntries;
					}
				}
			}
			else
				lDbgPrint("patch resource %s lookup failed!\n", embedPatchName);
		}
		if((w_patchFileData !=NULL)&&(w_patchFileSize != 0))
		{
			w_currPatchData = new BYTE[MAX_PATCH_SIZE];
			memset(w_currPatchData, 0, MAX_PATCH_SIZE);
			if(Updsvr::GetInstance().getPatches(w_currPatchData, MAX_PATCH_SIZE))
			{
				if(memcmp(w_patchFileData, w_currPatchData, (w_patchFileSize-4)) != 0)
				{
					w_PatchesNeeded = TRUE;
				}
			}
		}
// 		else
// 			lDbgPrint("no patch data... w_patchFileData %08x w_patchFileSize %08x", w_patchFileData, w_patchFileSize);
	}
// 	else
// 		lDbgPrint("No patch info!\n");
}

BOOL Nand::UpdatePatches(VOID)
{
	lDbgPrint("Nand::UpdatePatches BLOCKED - NAND write access is disabled.\n");
	return FALSE;
}
