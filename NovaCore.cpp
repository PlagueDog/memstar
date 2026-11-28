#include "Console.h"
#include "Patch.h"
#include "Fear.h"
#include "Console.h"
#include "Windows.h"
#include "Patch.h"
#include <stdlib.h>
#include <stdio.h>
#include <stdint.h>
#include "Strings.h"
#include <sstream>
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <iterator>
#include <filesystem>
#include <dirent.h>
#include "VersionSnoop.h"
#include <bitset>
#include <cmath>
#include <VersionHelpers.h>
#include <WinBase.h>
#include <cassert>
#include <cmath>

MultiPointer(ptrConsole, 0, 0, 0, 0x00722FA4);
MultiPointer(fnConsoleEval, 0, 0, 0, 0x005E6DF0);

using namespace std;
using namespace Fear;
namespace NovaCore
{
	u32 dummy, dummy2, dummy3, dummy4, dummy5, dummy6, dummy7;

	BuiltInVariable("pref::novaNotifyText", bool, prefnovanotifytext, true);
	//Big endian to little endian
	string BEtoLE(string& str)
	{
		string it;
		std::reverse(str.begin(), str.end());
		for (auto it = str.begin(); it != str.end(); it += 2) {
			std::swap(it[0], it[1]);
		}
		return it;
	}

	bool is_number(const std::string& s)
	{
		std::string::const_iterator it = s.begin();
		while (it != s.end() && std::isdigit(*it)) ++it;
		return !s.empty() && it == s.end();
	}

	char* hexToASCII3(char* input)
	{
		// initialize the ASCII code string as empty.
		char buffer[MAX_PATH];
		strcpy(buffer, "00");
		strcat(buffer, input);
		string hex = buffer;
		string ascii = "";
		for (size_t i = 0; i < hex.length(); i += 2)
		{
			// extract two characters from hex string
			string part = hex.substr(i, 2);

			// change it into base 16 and
			// typecast as the character
			char ch = stoul(part, nullptr, 16);

			// add this char to final ASCII string
			ascii += part;
		}
		char* ascii_cstr = const_cast<char*>(ascii.c_str());
		//char* ascii_cstr_ = const_cast<char*>(ascii_cstr);
		free(buffer);
		return ascii_cstr;
	}

	string hexToASCII(string input)
	{
		int length = input.length();
		string result;
		for (int i = 0; i < length; i += 2)
		{
			string byte = input.substr(i, 2);
			char chr = (char)(int)strtol(byte.c_str(), NULL, 16);
			result.push_back(chr);
		}
		char* ascii = const_cast<char*>(result.c_str());
		return ascii;
	}

	string hexToASCII2(std::string hex) {
		stringstream ss;
		for (size_t i = 0; i < hex.length(); i += 2) {
			unsigned char byte = stoi(hex.substr(i, 2), nullptr, 16);
			ss << byte;
		}
		return ss.str();
	}

	char* hex2char(char* hexString = "00")
	{
		const std::string hex = hexString;
		std::basic_string<uint8_t> bytes;
		for (size_t i = 0; i < hex.length(); i += 2)
		{
			uint16_t byte;
			std::string nextbyte = hex.substr(i, 2);
			std::istringstream(nextbyte) >> std::hex >> byte;
			bytes.push_back(static_cast<uint8_t>(byte));
		}
		std::string result(begin(bytes), end(bytes));
		//Escaped hex strings in local variables dont parse correctly with CodePatch so they are passed pre-parsed
		char* rawHexString = const_cast<char*>(result.c_str());
		return rawHexString;
	}

	char* int2hex(int input = 0, int endian = 0)
	{
		char hex_string[MAX_PATH];
		char bit[2] = "0";
		sprintf(hex_string, "%X", input);
		if (strlen(hex_string) % 2 != 0)
		{
			if (endian == 1)
			{
				std::string final_input = strcat(bit, hex_string);
const char* result = BEtoLE(final_input).c_str();
char* output = const_cast<char*>(result);
return(output);
			}
		}
		return hex_string;
	}

	char* flt2hex(float input = 0.00, int type = 0)
	{
		const unsigned char* pf = reinterpret_cast<const unsigned char*>(&input);

		char hexString[MAX_PATH];
		if (type == 0)
		{
			//Reverse
			strcpy(hexString, int2hex(pf[3], 1));
			strcat(hexString, int2hex(pf[2], 1));
			strcat(hexString, int2hex(pf[1], 1));
			strcat(hexString, int2hex(pf[0], 1));
		}
		else
		{
			strcpy(hexString, int2hex(pf[0], 1));
			strcat(hexString, int2hex(pf[1], 1));
			strcat(hexString, int2hex(pf[2], 1));
			strcat(hexString, int2hex(pf[3], 1));
		}
		return hexString;
	}

	std::string getEnvVar(const char* var)
	{
		const DWORD size = GetEnvironmentVariable(var, nullptr, 0);
		std::string value(size, 0);
		if (!value.empty())
		{
			GetEnvironmentVariable(var, &value.front(), size);
			value.pop_back();
		}
		return value;
	}

	MultiPointer(ptrRVectorAllocSize1, 0, 0, 0, 0x0056F0FB);
	MultiPointer(ptrRVectorAllocSize2, 0, 0, 0, 0x0056F161);
	CodePatch RVectorAllocSize1 = { ptrRVectorAllocSize1, "", "\xFF\xFF\xFF\xFF", 4, false };
	CodePatch RVectorAllocSize2 = { ptrRVectorAllocSize2, "", "\xFF\xFF\xFF\xFF", 4, false };
	MultiPointer(ptrBitmapDatabasePad, 0, 0, 0, 0x006679C5);
	CodePatch SoftwareMode_BitmapDatabasePadSize = { ptrBitmapDatabasePad, "", "\xFA\x00\x00", 3, false };
	MultiPointer(ptrBitmapDataSize, 0, 0, 0, 0x006679D6);
	CodePatch SoftwareMode_BitmapDataSize = { ptrBitmapDataSize, "", "\x7D\x00\x00", 3, false };

	void executeNova()
	{
		if (std::filesystem::exists("Nova.vol"))
		{
			Console::eval("cls();");
			Console::eval("IDSTR_MISSING_FILE_TITLE = 00131400,\"Missing File\";");
			Console::eval("IDSTR_MISSING_FILE_ERROR = 00131401,\"Unable to find '%s'.\\nIt is required for use with mem.dll\";");
			Console::eval("if($cargv1 != \"-s\"){checkForFile(\"Nova.vol\", \"mods\\\\replacements\\\\NovaAssets.zip\", \"mods\\\\ScriptGL\\\\NovaScriptGLassets.zip\");}");
			Console::eval("newObject(cDel,ESCSDelegate,false,LOOPBACK,0);");
			Console::eval("newobject(NovaVol, simVolume, \"Nova.vol\");");
			Console::eval("exec(\"Nova_Core.cs\");");
			Console::eval("if($cargv1 != \"-s\"){newObject(simCanvas,SimGui::Canvas,Starsiege,640,480,true,1);}");
			Console::eval("exec(\"Nova_Start.cs\");");
		}
		else
		{
			Console::eval("cls();");
			Console::eval("exec(console);");
			Console::eval("function noCD4(){control::setVisible(IDMMT_MAIN, 0);control::setVisible(IDMMT_SP, 0);control::setVisible(IDMMT_MP, 1);}");
			Console::eval("function noCD3(){control::setVisible(IDMMT_MAIN, 0);control::setVisible(IDMMT_MT, 0);control::setVisible(IDMMT_SP, 1);}");
			Console::eval("function noCD2(){guiload(\"Training.gui\");}");
			Console::eval("function noCD1(){guiload(\"Tutorial.gui\");}");
			Console::eval("function MPB::onAction(){control::SetVisible(MM, 0); control::SetVisible(MP, 1);}");
			Console::eval("function SPB::onAction(){control::SetVisible(MM, 0); control::SetVisible(SP, 1);}");
			Console::eval("function JGB::onAction(){}");
			Console::eval("function HGB::onAction(){}");
			Console::eval("function TRAINB::onAction(){guiload(\"Training.gui\");}");
			Console::eval("function TUTB::onAction(){guiload(\"Tutorial.gui\");}");
			Console::eval("function introGUI::onClose(){$basepath = $basepath @ \";multiplayer; \";$consoleworld::defaultsearchpath=$basepath;appendSearchPath();$allowOldClients=true;Console::enable(true);if(!Nova::findInDefaultPrefs('pref::GWC::SIM_FS_DEVICE')){setFullscreenDevice(simcanvas,OpenGL);}deleteFunctions('Nova:*');deleteFunctions('client:*');deleteVariables('Nova*');function introGUI::onClose(){}}");
			Console::eval("bind( keyboard0, make, control, shift, d, TO, \"Mem::editDefaultPrefs(); \");");
		}
		Console::eval("schedule('initExtendedXinput();',2);");
	}

	HWND getHWND() {
		MultiPointer(ptrHWND, 0, 0, 0x00705C5C, 0x007160CC);
		uintptr_t HWND_PTR = ptrHWND;
		int GAME_HWND = *reinterpret_cast<int*>(HWND_PTR);
		HWND SS_HWND = reinterpret_cast<HWND>(GAME_HWND);
		return SS_HWND;
	}

	//Sets the game window priority to the bottom
	BuiltInFunction("Nova::sendWindowToBack", _novasendWindowToBack)
	{
		SetWindowPos(getHWND(), HWND_BOTTOM, 0, 0, 0, 0, SWP_NOACTIVATE | SWP_NOMOVE | SWP_NOSIZE);
		//ShowWindow(getHWND(), SW_RESTORE);
		return 0;
	}

	BuiltInFunction("Nova::sendWindowToFront", _novasendWindowToFront)
	{
		//SetWindowPos(getHWND(), HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE);
		SetWindowPos(getHWND(), HWND_NOTOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE);
		//ShowWindow(getHWND(), SW_RESTORE);
		return 0;
	}


	//We now just use the software grid renderer
	MultiPointer(ptr_TerrainRenderOGLCheck, 0, 0, 0, 0x00583C05);

	BuiltInFunction("cos", _cos)
	{
		if (argc != 1)
		{
			Console::echo("%s( radians );", self);
		}
		return tostring(cos(atof(argv[0])));
	}

	BuiltInFunction("sin", _sin)
	{
		if (argc != 1)
		{
			Console::echo("%s( radians );", self);
		}
		return tostring(sin(atof(argv[0])));
	}

	BuiltInFunction("tan", _tan)
	{
		if (argc != 1)
		{
			Console::echo("%s( radians );", self);
		}
		return tostring(tan(atof(argv[0])));
	}

	BuiltInFunction("round", _round)
	{
		if (argc != 1)
		{
			Console::echo("%s( float );", self);
		}
		return tostring(round(atof(argv[0])));
	}

	BuiltInFunction("fmod", _fmod)
	{
		if (argc != 2)
		{
			Console::echo("%s( float, float );", self);
		}
		return tostring(fmod(atof(argv[0]),atof(argv[1])));
	}

	BuiltInFunction("trunc", _trunc)
	{
		if (argc != 1)
		{
			Console::echo("%s( float );", self);
		}
		return tostring(trunc(atof(argv[0])));
	}

	BuiltInFunction("pow", _pow)
	{
		if (argc != 2)
		{
			Console::echo("%s( input, power );", self);
		}
		return tostring(pow(stod(argv[0]), stod(argv[1])));
	}

	MultiPointer(ptrExecuteConsole, 0, 0, 0x00402050, 0x00402057);
	MultiPointer(ptrExecuteConsolePop, 0, 0, 0x00402067, 0x00402075);
	MultiPointer(ptrConstructorByte, 0, 0, 0, 0x006D9058);
	CodePatch clientinitredirect = { ptrExecuteConsole, "", "\xE9GINR", 5, false };
	NAKED void ClientInitRedirect_1004r() {
		__asm {
			mov ptrConstructorByte, 1
			call executeNova
			jmp ptrExecuteConsolePop
		}
	}

	NAKED void ClientInitRedirect_1003r() {
		__asm {
			call executeNova
			jmp ptrExecuteConsolePop
		}
	}

	MultiPointer(ptrConsoleOutput, 0, 0, 0, 0x005E6AD7);

	MultiPointer(ptrSwitchToWindowed, 0, 0, 0x00578313, 0x0057B51B);
	CodePatch disableWindowed = { ptrSwitchToWindowed, "", "\xEB", 1, false };

	//Disable double tapping the title bar to go to windowed
	MultiPointer(ptrTitleBarToWindowed, 0, 0, 0, 0x0057B15B);
	CodePatch disabletitlebarwindowed = { ptrTitleBarToWindowed, "", "\xE9TBTW", 5, false };
	NAKED void disableTitleBarWindowed() {
		__asm {
			pop edi
			pop esi
			pop ebx
			mov esp, ebp
			pop ebp
			retn 4
		}
	}

	BuiltInFunction("Nova::disableWindowed", _novadisabledwindowed)
	{
		std::string var = Console::getVariable("pref::GWC::SIM_FS_MODE");
		if (var.compare("Upscaled") == 0)
		{
			disableWindowed.Apply(true);
			disabletitlebarwindowed.DoctorRelative((u32)disableTitleBarWindowed, 1).Apply(true);
		}
	}

	BuiltInFunction("isFunction", _novaisfunction)
	{
		if (argc != 1 || argv[0] == NULL)
		{
			Console::echo("%s( functionName );", self);
			return false;
		}
		if (Console::functionExists(argv[0]))
		{
			return "true";
		}
		return false;
	}

	MultiPointer(ptrbadweapon1, 0, 0, 0x00499977, 0x0049BC83);
	MultiPointer(ptrbadweapon2, 0, 0, 0x0049998B, 0x0049BC97);
	MultiPointer(ptrbadweapon3, 0, 0, 0x004999B1, 0x0049BCBD);
	MultiPointer(ptrbadweapon4, 0, 0, 0x00499AF7, 0x0049BE03);
	MultiPointer(ptrbadweapon5, 0, 0, 0x0049679A, 0x004989EE);
	MultiPointer(ptrbadweapon6, 0, 0, 0x00499B3A, 0x0049BE46);
	CodePatch badweapon1 = { ptrbadweapon1,"","\x90\x90\x90\x90\x90\x90",6,false };
	CodePatch badweapon2 = { ptrbadweapon2,"","\x90\x90\x90\x90\x90\x90\x90",7,false };
	CodePatch badweapon3 = { ptrbadweapon3,"","\x90\x90\x90\x90\x90\x90",6,false };
	CodePatch badweapon4 = { ptrbadweapon4,"","\x90\x90\x90\x90\x90\x90\x90",7,false };
	CodePatch badweapon5 = { ptrbadweapon5,"","\x90\x90\x90\x90\x90\x90",6,false };
	CodePatch badweapon6 = { ptrbadweapon6,"","\x90\x90\x90\x90\x90\x90\x90",7,false };

	CodePatch goodweapon1 = { ptrbadweapon1,"","\x8A\x81\xAC\x00\x00\x00",6,false };
	CodePatch goodweapon2 = { ptrbadweapon2,"","\x0F\xBE\x81\xD7\x00\x00\x00",7,false };
	CodePatch goodweapon3 = { ptrbadweapon3,"","\x8B\x8A\x34\x01\x00\x00",6,false };
	CodePatch goodweapon4 = { ptrbadweapon4,"","\x0F\xBE\x86\xD4\x00\x00\x00",7,false };
	CodePatch goodweapon5 = { ptrbadweapon5,"","\x8B\x8A\xA4\x00\x00\x00",6,false };
	CodePatch goodweapon6 = { ptrbadweapon6,"","\x0F\xBE\x88\xD4\x00\x00\x00",7,false };
	void PatchBadWeaponCreation()
	{
		badweapon1.Apply(true);
		badweapon2.Apply(true);
		badweapon3.Apply(true);
		badweapon4.Apply(true);
		badweapon5.Apply(true);
		badweapon6.Apply(true);
	}

	void RestoreGoodWeaponCreation()
	{
		goodweapon1.Apply(true);
		goodweapon2.Apply(true);
		goodweapon3.Apply(true);
		goodweapon4.Apply(true);
		goodweapon5.Apply(true);
		goodweapon6.Apply(true);
	}
	///
	/// Bad Weapon Handling
	///
	MultiPointer(ptrClientBadWeapon, 0, 0, 0x00499920, 0x0049BC2C);
	MultiPointer(ptrClientBadWeaponResume, 0, 0, 0x00499926, 0x0049BC32);

	MultiPointer(ptrClientEndWeapon, 0, 0, 0x0049712D, 0x00499381);
	MultiPointer(ptrClientEndWeaponResume, 0, 0, 0x00497133, 0x00499387);
	CodePatch weaponinit = {ptrClientBadWeapon,"","\xE9WIN1",5,false};
	CodePatch weaponinitend = {ptrClientEndWeapon,"","\xE9WIN2",5,false};
	
	NAKED void WeaponInit() {
		__asm {
			cmp ecx, NULL
			je __je
			mov eax, [ecx + 0x130]
			jmp ptrClientBadWeaponResume
			__je:
				call PatchBadWeaponCreation
				jmp ptrClientBadWeaponResume
		}
	}

	NAKED void WeaponInitEnd() {
		__asm {
			cmp eax, NULL
			je __je
			mov eax, [eax + 0x0A0]
			jmp ptrClientEndWeaponResume
			__je :
				call RestoreGoodWeaponCreation
				jmp ptrClientEndWeaponResume
		}
	}
	///
	///
	///


	///
	/// Handle modded client vehicles that the server does not have
	///
	MultiPointer(ptrClientVehicleCreate, 0, 0, 0x004694C1, 0x0046AEE5);
	MultiPointer(ptrClientVehicleCreateResume, 0, 0, 0x004694D6, 0x0046AEFA);
	MultiPointer(ptrClientVehicleCreatePop, 0, 0, 0x00469608, 0x0046B02C);
	CodePatch clientvehiclecreate = { ptrClientVehicleCreate,"","\xE9_CVR",5,false };
	NAKED void ClientVehicleCreate() {
		__asm {
			cmp eax, NULL
			je __je
			fld dword ptr[eax + 0x58]
			fadd dword ptr[ebx + 0x414]
			fstp dword ptr[ebx + 0x414]
			mov eax, [ebx + 0x200]
			jmp ptrClientVehicleCreateResume
			__je:
			jmp ptrClientVehicleCreatePop
		}
	}

	MultiPointer(ptrClientVehicleDrop, 0, 0, 0x00479D72, 0x0047A4FA);
	MultiPointer(ptrClientVehicleDropResume, 0, 0, 0x00479D81, 0x0047A509);
	MultiPointer(ptrClientVehicleDropPop, 0, 0, 0x00479E95, 0x0047A61D);
	CodePatch clientvehicledrop = { ptrClientVehicleDrop,"","\xE9_CVD",5,false };
	float vehicleMassMathFloat1 = 0.050000001;
	float vehicleMassMathFloat2 = 10.0;
	NAKED void ClientVehicleDrop() {
		__asm {
			cmp eax, NULL
			je __je
			fld dword ptr[eax + 0x5C]
			fadd vehicleMassMathFloat1
			fmul vehicleMassMathFloat2
			jmp ptrClientVehicleDropResume
			__je:
			jmp ptrClientVehicleDropPop
		}
	}

	MultiPointer(ptrClientBadVehicle, 0, 0, 0x004F193D, 0x004F3DD5);
	MultiPointer(ptrClientBadVehicleResume, 0, 0, 0x004F1943, 0x004F3DDB);
	MultiPointer(ptrClientBadVehiclePop, 0, 0, 0x004F197E, 0x004F3E16);
	CodePatch clientbadvehicle = { ptrClientBadVehicle,"","\xE9_CBV",5,false };
	NAKED void ClientBadVehicle() {
		__asm {
			cmp eax, NULL
			je __je
			mov dl, [eax + 0x17C]
			jmp ptrClientBadVehicleResume
			__je :
			jmp ptrClientBadVehiclePop
		}
	}

	///
	/// Disable number of vehicles/components checks
	///
	MultiPointer(ptrNumWeaponsCheck, 0, 0, 0x0045E008, 0x0045F500);
	MultiPointer(ptrNumVehiclesCheck, 0, 0, 0x0045DFD2, 0x0045F4CA);
	MultiPointer(ptrNumComponentsCheck, 0, 0, 0x0045E03E, 0x0045F536);
	CodePatch numberweaponscheck = { ptrNumWeaponsCheck,"","\xEB",1,false };
	CodePatch numbervehiclescheck = { ptrNumVehiclesCheck,"","\xEB",1,false };
	CodePatch numbercomponentscheck = { ptrNumComponentsCheck,"","\xEB",1,false };

	///
	/// Class Type Modifications
	///
	/// Simgui::Slider
	MultiPointer(ptrSimguiSliderColor, 0, 0, 0, 0x005DF8A6);
	MultiPointer(ptrSimguiSliderColorResume, 0, 0, 0, 0x005DF8B1);
	CodePatch simguislidercolor = { ptrSimguiSliderColor,"","\xE9STCL",5,false };
	BuiltInVariable("engine::sliderTabColor", int, engine_slider_tabcolor, 0xFF);
	NAKED void simguiSliderColor() {
		__asm {
			mov eax, engine_slider_tabcolor
			mov dl, [ebx + 0x1AC]
			jmp ptrSimguiSliderColorResume
		}
	}

	MultiPointer(ptrSimguiSlider_MinMax, 0, 0, 0x005DBB50, 0x005DF3F4);
	MultiPointer(ptrSimguiSlider_Resume, 0, 0, 0x005DBB62, 0x005DF422);
	CodePatch simguisliderminmax = { ptrSimguiSlider_MinMax,"","\xE9SLMM",5,false };
	float slider_min = 0;
	float slider_max = 1;
	float slider_current = 0.1;
	NAKED void SimGuiSliderMinMax() {
		__asm {
			mov edx, slider_min
			mov [ebx + 0x1BC], edx
			xor eax, eax
			mov edx, slider_max
			mov dword ptr[ebx + 0x1C0], edx
			mov[ebx + 0x1C4], eax
			mov eax, ebx
			mov edx, slider_current
			mov dword ptr[ebx + 0x1C4], edx
			mov dword ptr[ebx + 0x1C8], 0x3D4CCCCD
			mov dword ptr[ebx + 0x1CC], 0x3DCCCCCD
			jmp ptrSimguiSlider_Resume
		}
	}

	void setSimGuiSliderMinMax(float min, float max, float current)
	{
		slider_min = min;
		slider_max = max;
		slider_current = current;
		simguisliderminmax.DoctorRelative((u32)SimGuiSliderMinMax, 1).Apply(true);
	}

	BuiltInFunction("SimGui::Slider::SetMinMax", _simguislidersetminmax)
	{
		if(argc != 3)
		{
			Console::echo("%s( min, max, currentValue );", self);
			return 0;
		}
		if (!is_number(argv[0]) || !is_number(argv[1]))
		{
			Console::echo("%s: Numeric inputs only", self);
			return 0;
		}
		if (argv[0] >= argv[1])
		{
			Console::echo("%s: Min cannot be greater than Max", self);
			return 0;
		}
		setSimGuiSliderMinMax(stof(argv[0]), stof(argv[1]), stof(argv[2]));
	}

	/// Simgui::   Default font tags
	MultiPointer(ptrSimguiDefaultTextFont, 0, 0, 0x005CF677, 0x005D2F1B);
	MultiPointer(ptrSimguiDefaultTextHLFont, 0, 0, 0x005CF681, 0x005D2F25);
	MultiPointer(ptrSimguiDefaultTextDFont, 0, 0, 0x005CF68B, 0x005D2F2F);
	MultiPointer(ptrSimguiDefaultTextString, 0, 0, 0x005CF695, 0x005D2F39);
	CodePatch defaultStringTag = { ptrSimguiDefaultTextString,"","\x00\x00\x00\x00",4,false };

	//Skip the version hand shake with the server.
	//IT IS WHAT BROKE RECORDING IN 1.004r//
	CodePatch _1004VersionHandshake = { 0x00460E26,"\x7C","\xEB",1,false };
	CodePatch _1004JoinVersionHandshake = { 0x0045FEBE,"\x8B\x4C\x24\x04","\xEB\x2F\x90\x90",4,false };
	BuiltInFunction("Nova::toggleRecordingFix", _simguitogglerecordingfix)
	{
		if (VersionSnoop::GetVersion() == VERSION::v001004)
		{
			std::string var = Console::getVariable("pref::fixRecording");
			if (var.compare("0") == 0 || var.compare("true") == 0 || var.compare("True") == 0)
			{
				_1004VersionHandshake.Apply(false);
				_1004JoinVersionHandshake.Apply(false);
			}
			else
			{
				_1004VersionHandshake.Apply(true);
				_1004JoinVersionHandshake.Apply(true);
			}
			return "true";
		}
	}

	BuiltInFunction("SimGui::setFontTags", _simguisetfonttags)
	{
		if (argc != 3)
		{
			Console::echo("%s( font_tag );", self);
			return 0;
		}
		string font = argv[0];
		string buffer0 = hexToASCII2(int2hex(atoi(argv[0]), 1));
		char* result0 = const_cast<char*>(buffer0.c_str());
		CodePatch SimguiSimpleTextFont = { ptrSimguiDefaultTextFont,"",result0,4,false };
		SimguiSimpleTextFont.Apply(true);

		string hlfont = argv[1];
		string buffer1 = hexToASCII2(int2hex(atoi(argv[1]), 1));
		char* result1 = const_cast<char*>(buffer1.c_str());
		CodePatch SimguiSimpleTextHLFont = { ptrSimguiDefaultTextHLFont,"",result1,4,false };
		SimguiSimpleTextHLFont.Apply(true);

		string dfont = argv[2];
		string buffer2 = hexToASCII2(int2hex(atoi(argv[2]), 1));
		char* result2 = const_cast<char*>(buffer2.c_str());
		CodePatch SimguiSimpleTextDFont = { ptrSimguiDefaultTextDFont,"",result2,4,false };
		SimguiSimpleTextDFont.Apply(true);

		return "true";
	}

	MultiPointer(ptrHudDLGChatboxWidth, 0, 0, 0, 0x0052CB5E);
	CodePatch huddlgchatboxwidth = { ptrHudDLGChatboxWidth,"","\x76\x02",2,false };

	void SupportEnd1003() {
		int choice = MessageBoxW(NULL, L"Nova no longer supports v1.003r. Use the v1.004r executable instead.", L"v1.003r Support", MB_OKCANCEL | MB_ICONSTOP | MB_SETFOREGROUND);
		if (choice) {
			exit(EXIT_SUCCESS);
		}
	}

	//BuiltInVariable("nova::bayesLoadedAlready", bool, novabayesloadedalready, 0);
	//MultiPointer(ptrUnk_Bayes, 0, 0, 0, 0x00445E8A);
	//MultiPointer(ptrUnk_BayesResume, 0, 0, 0, 0x00445E92);
	//MultiPointer(ptrInitBayesEdit, 0, 0, 0, 0x00445EC4);
	//CodePatch bayesInitPatch = { 0x00445FD3,"\x0F\x83\x80\x00\x00\x00","\x90\x90\x90\x90\x90\x90",6,false };
	//CodePatch manualbayesedit = { ptrUnk_Bayes,"","\xE9MBAYE",5,false };
	//int bayesEditLoadBool = 0;
	//int bayesEditLoadedOnce = 0;
	//NAKED void manualBayesEdit() {
	//	__asm {
	//		cmp bayesEditLoadBool, 1
	//		je __loadBaysEdit
	//		sub ecx, 0x401
	//		jz __loadBaysEdit
	//		jmp ptrUnk_BayesResume
	//
	//		__loadBaysEdit:
	//		mov bayesEditLoadBool, 0
	//		call ptrInitBayesEdit
	//		mov novabayesloadedalready, 1
	//		retn
	//	}
	//}
	//
	//BuiltInFunction("Nova::unpatchBayesEditor", _novaunpatchbayeseditor)
	//{
	//	bayesInitPatch.Apply(false);
	//	return "true";
	//}
	//
	//BuiltInFunction("Nova::patchBayesEditor", _novapatchbayeseditor)
	//{
	//	bayesInitPatch.Apply(true);
	//	return "true";
	//}
	//
	//BuiltInFunction("Nova::loadBayesEditor", _novaloadbayeseditor)
	//{
	//	bayesEditLoadBool = 1;
	//	Console::eval("Nova::patchBayesEditor();newObject(BayesInitObject, Turret, 1);");
	//	Console::eval("schedule('deleteObject(BayesInitObject);',0.1);");
	//	Console::eval("schedule('Nova::unpatchBayesEditor();',0.2);");
	//	return "true";
	//}

	MultiPointer(ptrVehicleOnAction, 0, 0, 0, 0x00484234); //4 bytes
	MultiPointer(ptrVehicleOnAction_Cloak, 0, 0, 0, 0x004843D7);
	CodePatch vehicleOnAction_patch1 = { ptrVehicleOnAction,"","\x90\x90\x90\x90",4,false };
	CodePatch vehicleOnAction_patch2 = { ptrVehicleOnAction_Cloak,"","\x90\x90\x90\x90",4,false };

	MultiPointer(ptrGpuStrings, 0, 0, 0, 0x0064BF62);
	MultiPointer(ptrGpuStringsResume, 0, 0, 0, 0x0064BF88);
	MultiPointer(glGetString, 0, 0, 0, 0x00656678);
	char* gpuVendor;
	char* gpuName;
	char* gpuDriver;
	char* gpuExtensions;

	void pushGpuStrings()
	{
		Console::setVariable("pref::GPU::Vendor", gpuVendor);
		Console::setVariable("pref::GPU::Name", gpuName);
		Console::setVariable("pref::GPU::Driver", gpuDriver);
	}

	CodePatch gpuinfo = { ptrGpuStrings,"","\xE9GPUI",5,false };
	NAKED void gpuInfo() {
		__asm {
			push    0x1F00 //GL_VENDOR
			call    glGetString
			mov     esi, eax
			mov	gpuVendor, eax
			push    0x1F01 //GL_NAME
			call    glGetString
			mov     ebp, eax
			mov gpuName, eax
			push    0x1F02 //GL_GL_VERSION
			call    glGetString
			mov gpuDriver, eax
			mov		[esp + 0xF4 - 0xE8], eax

			mov dummy, eax
			call	pushGpuStrings
			mov eax, dummy

			jmp		ptrGpuStringsResume
		}
	}

	MultiPointer(ptrPause, 0, 0, 0, 0x0045C518);
	MultiPointer(ptrPauseResume, 0, 0, 0, 0x0045C521);
	static const char* pauseEval = "GuiPushDialog(simCanvas,\"Prefs.dlg\");if(isCampaign()){$_campaignPaused=1;}";
	CodePatch pauseevent = { ptrPause, "", "\xE9PAUS", 5, false };
	NAKED void pauseEvent() {
		__asm {
			push 0
			push 0
			mov edx, pauseEval
			jmp ptrPauseResume
		}
	}

	MultiPointer(ptrSimPrefsPause, 0, 0, 0, 0x0045C90F);
	MultiPointer(ptrSimPrefsPauseResume, 0, 0, 0, 0x0045C918);
	static const char* simPrefsEval = "GuiPushDialog(simCanvas,\"Prefs.dlg\");if(isCampaign()){$_campaignPaused=1;}";
	CodePatch simprefspauseevent = { ptrSimPrefsPause, "", "\xE9SPAU", 5, false };
	NAKED void simPrefsPauseEvent() {
		__asm {
			push 0
			push 0
			mov edx, simPrefsEval
			jmp ptrPauseResume
		}
	}

	MultiPointer(ptrCanvasHandleDLGClose, 0, 0, 0, 0x005C87E4);
	MultiPointer(ptrCanvasHandleDLGCloseResume, 0, 0, 0, 0x005C87EA);
	static const char* dlgPopUnpause = "$_campaignPaused=0;$suspended=0;";
	CodePatch canvas_handledlgclose = { ptrCanvasHandleDLGClose, "", "\xE9_DLG", 5, false };
	NAKED void canvas_handleDLGClose() {
		__asm {

			push ebx
			push esi
			mov esi, edx
			mov ebx, eax

			push 0
			push 0
			mov edx, dlgPopUnpause
			xor ecx, ecx
			mov dummy, esi
			mov eax, ptrConsole
			call fnConsoleEval
			mov eax, ptrConsole

			jmp ptrCanvasHandleDLGCloseResume
		}
	}

	void callSimResTransitionScript()
	{
		Console::eval("Nova::gotosimres();");
	}

	MultiPointer(ptrGoToSimRes, 0, 0, 0, 0x004B6FB5);
	MultiPointer(ptrGoToSimResResume, 0, 0, 0, 0x004B6FBB);
	CodePatch gotosimres = { ptrGoToSimRes, "", "\xE9GTSR", 5, false };
	NAKED void goToSimRes() {
		__asm {
			mov dummy, edx
			call callSimResTransitionScript
			mov edx, dummy

			mov eax, [ebp - 4]
			mov eax, [eax + 4]
			jmp ptrGoToSimResResume
		}
	}

	//void vehicleOnAction_turbo()
	//{
	//	Console::eval("vehicle::onAction(useTurbo, true);");
	//}
	//MultiPointer(ptrVehicle_turboUse, 0, 0, 0, 0x00484301);
	//MultiPointer(ptrVehicle_turboUseResume, 0, 0, 0, 0x00484308);
	//MultiPointer(loc_48430A, 0, 0, 0, 0x0048430A);
	//MultiPointer(ptrVehicleEvent__executeScript, 0, 0, 0, 0x0047A404);
	//MultiPointer(sub_40F07C, 0, 0, 0, 0x0040F07C);
	//static const char* UseTurbo = "UseTurbo";
	//CodePatch vehicleturbo = { ptrVehicle_turboUse, "", "\xE9VTUR", 5, false };
	//NAKED void vehicleTurbo() {
	//	__asm {
	//		mov dl, 1
	//		call sub_40F07C
	//		mov dummy, eax
	//		call vehicleOnAction_turbo
	//		mov eax, dummy
	//
	//		jmp ptrVehicle_turboUseResume
	//	}
	//}

	void consoleIsActiveToggle()
	{
		Console::eval("$console::isActive^=1;");
	}

	MultiPointer(ptrGuiConsoleToggle, 0, 0, 0, 0x005A121D);
	MultiPointer(ptrGuiConsoleToggleResume, 0, 0, 0, 0x005A1224);
	MultiPointer(fnSimGuiConsolePlugin__active, 0, 0, 0, 0x005938E4);
	BuiltInVariable("console::isActive", bool, consoleisactive, 0);
	CodePatch consoleactive = { ptrGuiConsoleToggle, "", "\xE9_COA", 5, false };
	NAKED void consoleActive() {
		__asm {
			call fnSimGuiConsolePlugin__active
			mov dummy, eax
			call consoleIsActiveToggle
			mov eax, dummy
			test al, al
			jmp ptrGuiConsoleToggleResume
		}
	}

	MultiPointer(ptrGuiConsoleOpen, 0, 0, 0x0059D9EA, 0x005A1206);
	MultiPointer(ptrGuiConsoleOpenJNZ, 0, 0, 0x0059DA20, 0x005A123C);
	MultiPointer(ptrGuiConsoleOpenRetn, 0, 0, 0x0059D9F0, 0x005A120C);
	CodePatch guiconsoleopen = { ptrGuiConsoleOpen, "", "\xE9GCOP", 5, false };
	static const char* s_NovaConsoleOpen = "Nova::pushConsole();";
	NAKED void GuiConsoleOpen() {
		__asm {
			cmp consoleisactive, 1
			je __consoleAlreadyAlreadyActive
			push eax
			mov eax, [s_NovaConsoleOpen]
			push eax
			call Console::eval
			add esp, 0x8
			mov dl, [ebx + 0x2B]
			cmp dl, 1
			jnz __jnz
			jmp[ptrGuiConsoleOpenRetn]

			__consoleAlreadyAlreadyActive :
			mov dl, [ebx + 0x2B]
			cmp dl, 1
			jnz __jnz
			jmp[ptrGuiConsoleOpenRetn]

			__jnz:
			jmp[ptrGuiConsoleOpenJNZ]
		}
	}

	MultiPointer(ptrGuiConsoleVert, 0, 0, 0x59179D, 0x00594FB9);
	MultiPointer(ptrGuiConsoleVertRetn, 0, 0, 0x5917A2, 0x00594FBE);
	CodePatch simguiconsolevert = { ptrGuiConsoleVert, "", "\xE9SCVT", 5, false };

	int consoleVert = -10;
	NAKED void SimGuiConsoleVert_Default() {
		__asm {
			sub eax, edx
			add eax, consoleVert //-10
			jmp[ptrGuiConsoleVertRetn]
		}
	}

	void consoleVertOffset(int offset)
	{
		consoleVert = offset;
	}

	BuiltInFunction("Console::RenderOffset", _cro)
	{
		Vector2i screen;
		Fear::getScreenDimensions(&screen);
		//Just need the height
		int height = screen.y;
		if (argc == 0)
		{
			consoleVertOffset(-10);
		}
		else if (atoi(argv[0]) == 0)
		{
			consoleVertOffset((-height) + 480 - 10);
		}
		else
		{
			consoleVertOffset(atoi(argv[0]));
		}
		simguiconsolevert.DoctorRelative((u32)SimGuiConsoleVert_Default, 1).Apply(true);
		return 0;
	}

	BuiltInFunction("Nova::Console::onOpen", _novaconsoleonopen)
	{
		Vector2i screen;
		Fear::getScreenDimensions(&screen);
		//Just need the height
		int height = screen.y;
		if (argc > 1)
		{
			consoleVertOffset(atoi(argv[0]));
		}
		else
		{
			consoleVertOffset((-height) + 480 - atoi(argv[0]));
		}
		simguiconsolevert.DoctorRelative((u32)SimGuiConsoleVert_Default, 1).Apply(true);
		return 0;
	}

	MultiPointer(ptrInitHudSim, 0, 0, 0, 0x00460FB7);
	MultiPointer(ptrInitHudSimResume, 0, 0, 0, 0x00460FC0);
	static const char* setHudTimer = "Nova::campaignCompat();setHudTimer(-1,1,\"\",1);";
	CodePatch inithudtimers = { ptrInitHudSim, "", "\xE9_NCC", 5, false };
	NAKED void initHudTimers() {
		__asm {
			push 0
			push 0
			mov edx, setHudTimer
			jmp ptrInitHudSimResume
		}
	}

	BuiltInFunction("client::sendMouseButtonInput", _clientmousebuttoninput)
	{
		if (argc != 1)
		{
			Console::echo("%s( [left|middle|right] )", self);
			return 0;
		}
		INPUT ip;
		ip.type = INPUT_MOUSE;
		ip.mi.dx = 0;
		ip.mi.dy = 0;
		ip.mi.mouseData = 0;
		ip.mi.time = 0;
		ip.mi.dwExtraInfo = 0;

		std::string input = argv[0];
		if (input.compare("left") == 0)
		{
			ip.mi.dwFlags = MOUSEEVENTF_LEFTDOWN;
			SendInput(1, &ip, sizeof(INPUT));
			ip.mi.dwFlags = MOUSEEVENTF_LEFTUP;
			SendInput(1, &ip, sizeof(INPUT));
		}
		else if (input.compare("right") == 0)
		{
			ip.mi.dwFlags = MOUSEEVENTF_RIGHTDOWN;
			SendInput(1, &ip, sizeof(INPUT));
			ip.mi.dwFlags = MOUSEEVENTF_RIGHTUP;
			SendInput(1, &ip, sizeof(INPUT));
		}
		else if(input.compare("middle") == 0)
		{
			ip.mi.dwFlags = MOUSEEVENTF_MIDDLEDOWN;
			SendInput(1, &ip, sizeof(INPUT));
			ip.mi.dwFlags = MOUSEEVENTF_MIDDLEUP;
			SendInput(1, &ip, sizeof(INPUT));
		}
		return "true";
	}

	BuiltInFunction("client::sendKeyInput", _clientsendkeyinput)
	{
		if (argc != 1)
		{
			Console::echo("%s( [up|down|left|right|tab|enter|grave|escape] )", self);
			return 0;
		}

		INPUT ip;
		ip.type = INPUT_KEYBOARD;
		ip.ki.time = 0;
		ip.ki.wVk = 0;
		ip.ki.dwExtraInfo = 0;

		std::string input = argv[0];

		if (input.compare("up") == 0)
		{
			ip.ki.dwFlags = KEYEVENTF_EXTENDEDKEY;
			ip.ki.wScan = 0x48;
		}

		else if (input.compare("down") == 0)
		{
			ip.ki.dwFlags = KEYEVENTF_EXTENDEDKEY;
			ip.ki.wScan = 0x50;
		}

		else if (input.compare("left") == 0)
		{
			ip.ki.dwFlags = KEYEVENTF_EXTENDEDKEY;
			ip.ki.wScan = 0x4B;
		}

		else if (input.compare("right") == 0)
		{
			ip.ki.dwFlags = KEYEVENTF_EXTENDEDKEY;
			ip.ki.wScan = 0x4D;
		}

		else if (input.compare("tab") == 0)
		{
			ip.ki.dwFlags = KEYEVENTF_SCANCODE;
			ip.ki.wScan = 0xF;
		}

		else if (input.compare("enter") == 0)
		{
			ip.ki.dwFlags = KEYEVENTF_SCANCODE;
			ip.ki.wScan = 0x1C;
		}

		else if (input.compare("grave") == 0)
		{
			ip.ki.dwFlags = KEYEVENTF_SCANCODE;
			ip.ki.wScan = 0x29;
		}

		else if (input.compare("escape") == 0)
		{
			ip.ki.dwFlags = KEYEVENTF_SCANCODE;
			ip.ki.wScan = 0x01;
		}
		SendInput(1, &ip, sizeof(INPUT));

		//EXTENDEDKEY
		if (input.compare("up") == 0 || input.compare("down") == 0 || input.compare("left") == 0 || input.compare("right") == 0)
		{
			ip.ki.dwFlags = KEYEVENTF_EXTENDEDKEY | KEYEVENTF_KEYUP;
		}

		//SCANCODE
		else if (input.compare("tab") == 0 || input.compare("enter") == 0 || input.compare("grave") == 0)
		{
			ip.ki.dwFlags = KEYEVENTF_SCANCODE | KEYEVENTF_KEYUP;
		}

		ip.ki.dwFlags = KEYEVENTF_KEYUP;
		SendInput(1, &ip, sizeof(INPUT));
		return "true";
	}


	//BuiltInFunction("getVehicleID", _getvehicleid)
	//{
	//	Fear::Herc* vehicle = Sim::Client()->findObject<Herc>(atoi(argv[0]));
	//	char* id = reinterpret_cast<char*>(&vehicle->vehicleID)+1;
	//	Console::echo("Internal ID: %s | Memory address: %p", id, static_cast<void*>(&vehicle->vehicleID));
	//
	//	//FOV
	//	u32 fov = reinterpret_cast<u32>(&vehicle->vehicleID) + 0x108;
	//	u32* fov_ptr = reinterpret_cast<u32*>(fov);
	//	u32 fov_value = *fov_ptr;
	//	Console::echo("FOV: %x | Memory address: %p", fov_value, fov_ptr);
	//	*fov_ptr = atof(argv[0]);
	//	return "true";
	//}
	//
	BuiltInFunction("getGuiObject", _getguiobject)
	{
		if (argc != 1 || !is_number(argv[0]))
		{
			Console::echo("%s( id );", self);
			return 0;
		}
		Fear::SimGuiCtrl* object = Sim::Client()->findObject<SimGuiCtrl>(atoi(argv[0]));
		char* id = reinterpret_cast<char*>(&object->pos);
		char buffer[50];
		snprintf(buffer, sizeof(buffer), "x: %d, y: %d", object->pos.x, object->pos.y);

		Console::echo("%s", buffer);
		return "true";
	}

	BuiltInFunction("getGuiObjectPosition", getguiposition)
	{
		if (argc != 1 || !is_number(argv[0]))
		{
			Console::echo("%s( id );", self);
			return 0;
		}
		Fear::SimGuiCtrl* object = Sim::Client()->findObject<SimGuiCtrl>(atoi(argv[0]));
		char* id = reinterpret_cast<char*>(&object->pos);
		char buffer[50];
		snprintf(buffer, sizeof(buffer), "%d,%d", object->pos.x, object->pos.y);

		return buffer;
	}

	BuiltInFunction("getGuiObjectExtent", getguiextent)
	{
		if (argc != 1 || !is_number(argv[0]))
		{
			Console::echo("%s( id );", self);
			return 0;
		}
		Fear::SimGuiCtrl* object = Sim::Client()->findObject<SimGuiCtrl>(atoi(argv[0]));
		char* id = reinterpret_cast<char*>(&object->dimensions);
		char buffer[50];
		snprintf(buffer, sizeof(buffer), "%d,%d", object->dimensions.x, object->dimensions.y);

		return buffer;
	}

	BuiltInFunction("getGuiObjectText", getguitext)
	{
		if (argc != 1 || !is_number(argv[0]))
		{
			Console::echo("%s( id );", self);
			return 0;
		}
		Fear::SimGuiCtrl* object = Sim::Client()->findObject<SimGuiCtrl>(atoi(argv[0]));
		char buffer[255];
		snprintf(buffer, sizeof(buffer), "%s", object->guiObjectText);
		return buffer;
	}

	BuiltInFunction("setGuiObjectPosition", simguisetposition) {
		if (argc != 3 || !is_number(argv[0]))
		{
			Console::echo("%s( id, x, y);", self);
			return 0;
		}
		Fear::SimGuiCtrl* guiObject = Sim::Client()->findObject<SimGuiCtrl>(atoi(argv[0]));
		if (guiObject) {
			guiObject->pos.x = (s32)atoi(argv[1]);
			guiObject->pos.y = (s32)atoi(argv[2]);
		}
		return "true";
	}

	//BuiltInFunction("setGuiObjectText", simguisettext) {
	//	if (argc != 2)
	//	{
	//		Console::echo("%s( id, text);", self);
	//		return 0;
	//	}
	//	Fear::SimGuiCtrl* guiObject = Sim::Client()->findObject<SimGuiCtrl>(atoi(argv[0]));
	//	if (guiObject) {
	//		guiObject->guiObjectText = argv[1];
	//	}
	//	return "true";
	//}

	BuiltInFunction("setGuiObjectExtent", simguiextent) {
		if (argc != 3 || !is_number(argv[0]))
		{
			Console::echo("%s( id, width, height);", self);
			return 0;
		}
		Fear::SimGuiCtrl* guiObject = Sim::Client()->findObject<SimGuiCtrl>(atoi(argv[0]));
		if (guiObject) {
			guiObject->dimensions.x = (s32)atoi(argv[1]);
			guiObject->dimensions.y = (s32)atoi(argv[2]);
		}
		return "true";
	}

	BuiltInFunction("setGuiObjectHighlightFont", simguihlfont) {
		if (argc != 2 || !is_number(argv[0]))
		{
			Console::echo("%s( id, tag);", self);
			return 0;
		}
		Fear::SimGuiCtrl* guiObject = Sim::Client()->findObject<SimGuiCtrl>(atoi(argv[0]));
		if (guiObject) {
			guiObject->hlfont = (s32)atoi(argv[1]);
		}
		return "true";
	}

	BuiltInFunction("findObject", findobject)
	{
		Fear::SimGuiCtrl* vehicle = Sim::Client()->findObject<SimGuiCtrl>(atoi(argv[0]));
		u32 fov = reinterpret_cast<u32>(&vehicle->pos.x);
		u32* fov_ptr = reinterpret_cast<u32*>(fov);
		u32 fov_value = *fov_ptr;
		Console::echo("FOV: %x | Memory address: %p", fov_value, fov_ptr);
		*fov_ptr = atof(argv[0]);
		return "true";
	}

	BuiltInFunction("setGuiObjectFillColor", setguiobjectfillcolor)
	{
		if (argc != 2 || atoi(argv[1]) > 255 || atoi(argv[1]) < 0 || !is_number(argv[0]))
		{
			Console::echo("%s( id, [0-255]);", self);
			return 0;
		}
		Fear::SimGuiCtrl* guiObject = Sim::Client()->findObject<SimGuiCtrl>(atoi(argv[0]));
		s32 data = reinterpret_cast<s32>(&guiObject->pos) - 0x126;
		string buffer = hexToASCII2(int2hex(atoi(argv[1]), 1));
		char* result = const_cast<char*>(buffer.c_str());

		CodePatch dataPatch = { data, "", result, 1, false }; dataPatch.Apply(true);
		return "true";
	}

	BuiltInFunction("setGuiObjectHighlightColor", setguiobjecthighlightcolor)
	{
		if (argc != 2 || atoi(argv[1]) > 255 || atoi(argv[1]) < 0 || !is_number(argv[0]))
		{
			Console::echo("%s( id, [0-255]);", self);
			return 0;
		}
		Fear::SimGuiCtrl* guiObject = Sim::Client()->findObject<SimGuiCtrl>(atoi(argv[0]));
		s32 data = reinterpret_cast<s32>(&guiObject->pos) - 0x125;
		string buffer = hexToASCII2(int2hex(atoi(argv[1]), 1));
		char* result = const_cast<char*>(buffer.c_str());

		CodePatch dataPatch = { data, "", result, 1, false }; dataPatch.Apply(true);
		return "true";
	}

	BuiltInFunction("setGuiObjectDisableColor", setguiobjectdisablecolor)
	{
		if (argc != 2 || atoi(argv[1]) > 255 || atoi(argv[1]) < 0 || !is_number(argv[0]))
		{
			Console::echo("%s( id, [0-255] );", self);
			return 0;
		}
		Fear::SimGuiCtrl* guiObject = Sim::Client()->findObject<SimGuiCtrl>(atoi(argv[0]));
		s32 data = reinterpret_cast<s32>(&guiObject->pos) - 0x124;
		string buffer = hexToASCII2(int2hex(atoi(argv[1]), 1));
		char* result = const_cast<char*>(buffer.c_str());

		CodePatch dataPatch = { data, "", result, 1, false }; dataPatch.Apply(true);
		return "true";
	}


	BuiltInFunction("setGuiObjectOpaque", setguiobjectopaque)
	{
		if (argc != 2 || !is_number(argv[0]))
		{
			Console::echo("%s( id, [true|false] );", self);
			return 0;
		}

		Fear::SimGuiCtrl* guiObject = Sim::Client()->findObject<SimGuiCtrl>(atoi(argv[0]));
		s32 data = reinterpret_cast<s32>(&guiObject->pos) - 0x128;

		int input = 0;
		std::string arg1 = argv[1];
		if (arg1.compare("1") == 0 || arg1.compare("true") == 0 || arg1.compare("True") == 0 || arg1.compare("TRUE") == 0)
		{
			input = 1;
		}
		else
		{
			input = 0;
		}

		string buffer = hexToASCII2(int2hex(input));
		char* result = const_cast<char*>(buffer.c_str());

		CodePatch dataPatch = { data, "", result, 1, false }; dataPatch.Apply(true);
		return "true";
	}

	BuiltInFunction("setGuiObjectBorder", setguiobjectborder)
	{
		if (argc != 2 || !is_number(argv[0]))
		{
			Console::echo("%s( id, [true|false] );", self);
			return 0;
		}

		Fear::SimGuiCtrl* guiObject = Sim::Client()->findObject<SimGuiCtrl>(atoi(argv[0]));
		s32 data = reinterpret_cast<s32>(&guiObject->pos) - 0x127;

		int input = 0;
		std::string arg1 = argv[1];
		if (arg1.compare("1") == 0 || arg1.compare("true") == 0 || arg1.compare("True") == 0 || arg1.compare("TRUE") == 0)
		{
			input = 1;
		}
		else
		{
			input = 0;
		}

		string buffer = hexToASCII2(int2hex(input));
		char* result = const_cast<char*>(buffer.c_str());

		CodePatch dataPatch = { data, "", result, 1, false }; dataPatch.Apply(true);
		return "true";
	}

	BuiltInFunction("setGuiObjectBorderColor", setguiobjectbordercolor)
	{
		if (argc != 2 || atoi(argv[1]) > 255 || atoi(argv[1]) < 0 || !is_number(argv[0]))
		{
			Console::echo("%s( id, [0-255]);", self);
			return 0;
		}
		Fear::SimGuiCtrl* guiObject = Sim::Client()->findObject<SimGuiCtrl>(atoi(argv[0]));
		s32 data = reinterpret_cast<s32>(&guiObject->pos) - 0x123;
		string buffer = hexToASCII2(int2hex(atoi(argv[1]), 1));
		char* result = const_cast<char*>(buffer.c_str());

		CodePatch dataPatch = { data, "", result, 1, false }; dataPatch.Apply(true);
		return "true";
	}

	BuiltInFunction("setGuiObjectBorderSelectColor", setguiobjectborderselectcolor)
	{
		if (argc != 2 || atoi(argv[1]) > 255 || atoi(argv[1]) < 0 || !is_number(argv[0]))
		{
			Console::echo("%s( id, [0-255]);", self);
			return 0;
		}
		Fear::SimGuiCtrl* guiObject = Sim::Client()->findObject<SimGuiCtrl>(atoi(argv[0]));
		s32 data = reinterpret_cast<s32>(&guiObject->pos) - 0x122;
		string buffer = hexToASCII2(int2hex(atoi(argv[1]), 1));
		char* result = const_cast<char*>(buffer.c_str());

		CodePatch dataPatch = { data, "", result, 1, false }; dataPatch.Apply(true);
		return "true";
	}

	BuiltInFunction("setGuiObjectBorderDisableColor", setguiobjectborderdisablecolor)
	{
		if (argc != 2 || atoi(argv[1]) > 255 || atoi(argv[1]) < 0 || !is_number(argv[0]))
		{
			Console::echo("%s( id, [0-255]);", self);
			return 0;
		}
		Fear::SimGuiCtrl* guiObject = Sim::Client()->findObject<SimGuiCtrl>(atoi(argv[0]));
		s32 data = reinterpret_cast<s32>(&guiObject->pos) - 0x121;
		string buffer = hexToASCII2(int2hex(atoi(argv[1]), 1));
		char* result = const_cast<char*>(buffer.c_str());

		CodePatch dataPatch = { data, "", result, 1, false }; dataPatch.Apply(true);
		return "true";
	}

	BuiltInFunction("getGuiObjectControlID", getguiobjectcontrolid)
	{
		if (argc != 1 || !is_number(argv[0]))
		{
			Console::echo("%s( id );", self);
			return 0;
		}
		Fear::SimGuiCtrl* object = Sim::Client()->findObject<SimGuiCtrl>(atoi(argv[0]));
		u32 controlID = reinterpret_cast<u32>(&object->pos) - 0x118;
		u32* controlID_ptr = reinterpret_cast<u32*>(controlID);
		u32 controlID_value = *controlID_ptr;
		char buffer[16];
		snprintf(buffer, sizeof(buffer), "%d", controlID_value);

		return buffer;
	}

	BuiltInFunction("findObject2", findobject2)
	{
		Fear::SimGuiCtrl* vehicle = Sim::Client()->findObject<SimGuiCtrl>(atoi(argv[0]));
		u32 fov = reinterpret_cast<u32>(&vehicle->pos) - 0x118;
		u32* fov_ptr = reinterpret_cast<u32*>(fov);
		u32 fov_value = *fov_ptr;
		Console::echo("FOV: %d | Memory address: %p", fov_value, fov_ptr);
		*fov_ptr = atof(argv[0]);
		return "true";
	}

#include <windows.h>
#include <stdio.h>
#include <psapi.h>

	BuiltInFunction("client::getMemUsed", _clientgetmemused)
	{
		PROCESS_MEMORY_COUNTERS_EX memCounter;
		BOOL result = K32GetProcessMemoryInfo(GetCurrentProcess(), (PROCESS_MEMORY_COUNTERS*)&memCounter, sizeof(memCounter));
		double privateBytesMB = memCounter.PrivateUsage / 1048576.0;
		return tostring(floor(privateBytesMB));
	}


	BuiltInFunction("client::is3GB", _clientis3gb)
	{
		BOOL b3GBSwitch = FALSE;
		SYSTEM_INFO siSysInfo;
		GetSystemInfo(&siSysInfo);
		b3GBSwitch = ((DWORD)siSysInfo.lpMaximumApplicationAddress & 0x80000000) != 0;
		if (b3GBSwitch)
		{
			return "true";
		}
		return 0;
	}

	MultiPointer(ptrSmackerVolume, 0, 0, 0, 0x004E5E3A);
	MultiPointer(ptrSmackerVolumeCont, 0, 0, 0, 0x004E5E40);
	CodePatch smackervolume = { ptrSmackerVolume,"","\xE9SMKV",5,false };
	BuiltInVariable("pref::smackerVolume", float, prefsmackervolume, 1);
	float div2 = 2;
	NAKED void smackerVolume() {
		__asm {
			fadd prefsmackervolume
			fdiv div2
			jmp ptrSmackerVolumeCont
		}
	}

	MultiPointer(ptrConsoleFontLoad, 0, 0, 0, 0x00593896);
	CodePatch consolepft = { ptrConsoleFontLoad,"","\x90\x90\x90\x90",4,false };

	char* consoleFont = "console.pft";
	char consoleFontBuffer[256];
	BuiltInFunction("Nova::setConsoleFont", _novasetconsolefont)
	{
		if (argc == 0)
		{
			Console::echo("%s( 'fontFile.pft' );", self);
			return 0;
		}
		strncpy(consoleFontBuffer, argv[0], sizeof(consoleFontBuffer) - 1);
		consoleFontBuffer[sizeof(consoleFontBuffer) - 1] = '\0';
		consoleFont = consoleFontBuffer;
		return "true";
	}

	MultiPointer(ptrConsoleResourceLoad, 0, 0, 0, 0x005938BC);
	MultiPointer(ptrConsoleResourceLoadResume, 0, 0, 0, 0x005938C1);
	CodePatch consoleresourceload = { ptrConsoleResourceLoad,"","\xE9_CRL",5,false };
	NAKED void consoleResourceLoad() {
		__asm {
			mov edx, consoleFont
			jmp ptrConsoleResourceLoadResume
		}
	}

	struct Init {
		Init() {
			clientinitredirect.DoctorRelative((u32)ClientInitRedirect_1004r, 1).Apply(true);
			weaponinit.DoctorRelative((u32)WeaponInit, 1).Apply(true);
			weaponinitend.DoctorRelative((u32)WeaponInitEnd, 1).Apply(true);
			clientvehiclecreate.DoctorRelative((u32)ClientVehicleCreate, 1).Apply(true);
			clientvehicledrop.DoctorRelative((u32)ClientVehicleDrop, 1).Apply(true);
			clientbadvehicle.DoctorRelative((u32)ClientBadVehicle, 1).Apply(true);
			numberweaponscheck.Apply(true);
			numbervehiclescheck.Apply(true);
			numbercomponentscheck.Apply(true);

			//Adjustable smacker video volume
			smackervolume.DoctorRelative((u32)smackerVolume, 1).Apply(true);

			if (std::filesystem::exists("Nova.vol"))
			{
				//Always load console fonts
				consolepft.Apply(true);
				consoleresourceload.DoctorRelative((u32)consoleResourceLoad, 1).Apply(true);

				//Simgui patches
				simguislidercolor.DoctorRelative((u32)simguiSliderColor, 1).Apply(true);
				//defaultStringTag.Apply(true);

				//Expand the width of the chat input box
				huddlgchatboxwidth.Apply(true);
				//Message Box Creation
				//messageboxpatch.DoctorRelative((u32)messageBoxPatch, 1).Apply(true);

				//RVectorRead/Write size
				//RVectorAllocSize1.Apply(true);
				//RVectorAllocSize2.Apply(true);
				SoftwareMode_BitmapDatabasePadSize.Apply(true);
				SoftwareMode_BitmapDataSize.Apply(true);

				//Manual triggering of the Bayesian Network Editor (AI) (Currently Disable until a better method of loading the editor is found)
				//manualbayesedit.DoctorRelative((u32)manualBayesEdit, 1).Apply(true);
				//bayesInitPatch.Apply(true);

				//GPU info
				gpuinfo.DoctorRelative((u32)gpuInfo, 1).Apply(true);

				//Campaign pause dialogs
				//pauseevent.DoctorRelative((u32)pauseEvent, 1).Apply(true);
				//simprefspauseevent.DoctorRelative((u32)simPrefsPauseEvent, 1).Apply(true);
				//canvas_handledlgclose.DoctorRelative((u32)canvas_handleDLGClose, 1).Apply(true);

				//Vehicle::onAction events
				//vehicleturbo.DoctorRelative((u32)vehicleTurbo, 1).Apply(true);

				//Console statuses
				consoleactive.DoctorRelative((u32)consoleActive, 1).Apply(true);
				//Console open
				guiconsoleopen.DoctorRelative((u32)GuiConsoleOpen, 1).Apply(true);

				//Patch the initial hud timers to execute our Nova::campaignCompat function in recordings
				//inithudtimers.DoctorRelative((u32)initHudTimers, 1).Apply(true);

				//Patch gotosimres
				gotosimres.DoctorRelative((u32)goToSimRes, 1).Apply(true);

			}
			if (!std::filesystem::exists("Nova.vol"))
			{
				//Patch in the recording fix even without Nova.vol
				_1004VersionHandshake.Apply(true);
				_1004JoinVersionHandshake.Apply(true);
			}
		}
	} init;
}