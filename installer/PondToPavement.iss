; Pond to Pavement: per-user installer (Inno Setup 6, free). Built by tools/package.py:
;   ISCC /DStageDir=<staged PondToPavement folder> /DAppVersion=<date> /O<out> /F<name> installer\PondToPavement.iss
; No admin rights: installs into %LOCALAPPDATA%\Programs\Pond to Pavement, Start-menu shortcut (and an optional desktop
; shortcut) with our icon, and an uninstaller in Settings > Apps. It installs our files only: never a ROM, and the
; player's settings, saves and cache (in their settings folder) stay when it is uninstalled.

#ifndef StageDir
  #error StageDir must point at the staged PondToPavement folder
#endif
; AppVersion: package.py passes the VERSION file at the repo root (the launcher reads it too)
#ifndef AppVersion
  #define AppVersion "0.1.0"
#endif

[Setup]
AppId={{6F2B7C1E-4E0A-4F5D-9C1B-3D8E2A7B5F10}
AppName=Pond to Pavement
AppVersion={#AppVersion}
AppPublisher=Pond to Pavement Project
AppPublisherURL=https://github.com/ablindingnight/btdd-port
AppSupportURL=https://github.com/ablindingnight/btdd-port/issues
AppUpdatesURL=https://github.com/ablindingnight/btdd-port/releases
VersionInfoVersion={#AppVersion}.0
VersionInfoCompany=Pond to Pavement Project
VersionInfoDescription=Pond to Pavement Installer
VersionInfoProductName=Pond to Pavement
VersionInfoProductVersion={#AppVersion}
VersionInfoCopyright=Copyright (c) Pond to Pavement Contributors (MIT License)
DefaultDirName={autopf}\Pond to Pavement
DefaultGroupName=Pond to Pavement
PrivilegesRequired=lowest
PrivilegesRequiredOverridesAllowed=
DisableProgramGroupPage=yes
OutputBaseFilename=PondToPavement-setup
SetupIconFile=..\res\win\pondtopavement.ico
UninstallDisplayIcon={app}\PondToPavement.exe
UninstallDisplayName=Pond to Pavement
Compression=lzma2/normal
SolidCompression=no
WizardStyle=modern
ArchitecturesAllowed=x64compatible
ArchitecturesInstallIn64BitMode=x64compatible
LicenseFile={#StageDir}\LICENSE.txt

[Tasks]
Name: "desktopicon"; Description: "Put a shortcut on my desktop"; GroupDescription: "Shortcuts:"

[Files]
Source: "{#StageDir}\*"; DestDir: "{app}"; Flags: recursesubdirs createallsubdirs ignoreversion

[Icons]
Name: "{group}\Pond to Pavement"; Filename: "{app}\PondToPavement.exe"; WorkingDir: "{app}"
Name: "{group}\Uninstall Pond to Pavement"; Filename: "{uninstallexe}"
Name: "{autodesktop}\Pond to Pavement"; Filename: "{app}\PondToPavement.exe"; WorkingDir: "{app}"; Tasks: desktopicon

[Run]
Filename: "{app}\PondToPavement.exe"; Description: "Start Pond to Pavement"; Flags: nowait postinstall skipifsilent
Filename: "{app}\PondToPavement.exe"; Flags: nowait skipifnotsilent; Check: WantAutostart

[Code]
function WantAutostart: Boolean;
begin
  Result := ExpandConstant('{param:AUTOSTART|0}') = '1';
end;
