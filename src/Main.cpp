#include "Source.hpp"
#include "Config.hpp"
#include "asciiart.h"
#include "imgui.h"

// ClientMod emulator
BOOL APIENTRY CMEMU_DllMain(HMODULE hModule,
	DWORD  ul_reason_for_call,
	LPVOID lpReserved
);
void printfdbg(const char* format, ...);

// globals
static HMODULE g_dm_hmod;
static LPVOID g_dm_lpreserved;

void Eject()
{
	if( !Source::Release() )
		DPRINT( XorStr( "[Eject] Can't release 'Source' hooks!" ) );

	Sleep( 1000 );
	Source::Free();
	Config::Release();
}

void EnableCMEMU() {
	CMEMU_DllMain(g_dm_hmod, DLL_PROCESS_ATTACH, g_dm_lpreserved);
	
}

void Heart( HMODULE hMod )
{

	Config::Startup( hMod );
	
	if( !Source::Startup() )
	{
		DPRINT( XorStr( "[Startup] Can't initialize 'Source' hooks! Ejecting!" ) );
		Eject();
		FreeLibraryAndExitThread( hMod, EXIT_SUCCESS );
	}
	
	informant_ascii::PrintArt();

	while( !Shared::m_bEject )
	{
		if( Shared::m_bLoad )
		{
			Config::Load( Shared::m_strConfig );
			//ImGui::LoadSettings( std::string( Config::GetPath() + XorStr( "gui" ) ).c_str() );
			Shared::m_bLoad = false;
		}

		if( Shared::m_bSave )
		{
			Config::Save( Shared::m_strConfig );
			//ImGui::SaveSettings( std::string( Config::GetPath() + XorStr( "gui" ) ).c_str() );
			Shared::m_bSave = false;
		}

		Sleep( 100 );
	}

	Eject();
	FreeLibraryAndExitThread( hMod, EXIT_SUCCESS );
}

void OnProcessAttach( HMODULE hMod, LPVOID lpReserved )
{
	Shared::m_pVars = new Shared::Vars;

	DisableThreadLibraryCalls( hMod );
	CreateThread( NULL, NULL, ( LPTHREAD_START_ROUTINE )Heart, ( LPVOID )hMod, NULL, NULL );

	g_dm_hmod = hMod;
	g_dm_lpreserved = lpReserved;
}

void OnProcessDetach()
{
	Eject();
}

BOOL WINAPI DllMain( HMODULE hMod, DWORD dwReason, LPVOID lpReserved )
{
	switch( dwReason )
	{
		case DLL_PROCESS_ATTACH:
		{
			OnProcessAttach( hMod, lpReserved );
			break;
		}
		case DLL_PROCESS_DETACH:
		{
			OnProcessDetach();
			break;
		}
	}

	return TRUE;
}