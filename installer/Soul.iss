; Makes Soul-Setup.exe from the files in the Soul folder that the Soul workflow puts together.
#ifndef Version
  #define Version "0.0.0"
#endif

[Setup]
AppId={{B7E0B1C4-3D0E-4B57-9A63-5C1F0D9E7A15}
AppName=Soul
AppVersion={#Version}
AppVerName=Soul {#Version}
AppPublisher=Shenaniganz
VersionInfoVersion={#Version}
DefaultDirName={autopf}\Soul
DisableProgramGroupPage=yes
DisableDirPage=auto
PrivilegesRequired=lowest
PrivilegesRequiredOverridesAllowed=dialog commandline
ArchitecturesAllowed=x64compatible
ArchitecturesInstallIn64BitMode=x64compatible
MinVersion=10.0
LicenseFile=..\LICENSE
UninstallDisplayIcon={app}\Soul.exe
WizardStyle=modern
Compression=lzma2/max
SolidCompression=yes
CloseApplications=yes
OutputDir=..
OutputBaseFilename=Soul-Setup

[Tasks]
Name: desktopicon; Description: "Put Soul on the desktop"; Flags: unchecked

[Files]
Source: "..\package\*"; DestDir: "{app}"; Excludes: "\Soul.vst3"; Flags: ignoreversion recursesubdirs
Source: "..\package\Soul.vst3\*"; DestDir: "{autocf64}\VST3\Soul.vst3"; Flags: ignoreversion recursesubdirs

[Icons]
Name: "{autoprograms}\Soul"; Filename: "{app}\Soul.exe"
Name: "{autodesktop}\Soul"; Filename: "{app}\Soul.exe"; Tasks: desktopicon

[Registry]
; Where the plugin, and Root, find the app.
; Version 0.1.0 wrote it under another name.
Root: HKA; Subkey: "Software\Dark Tools\Soul"; ValueType: none; Flags: deletekey
Root: HKA; Subkey: "Software\Shenaniganz\Soul"; ValueType: string; ValueName: "App"; ValueData: "{app}\Soul.exe"; Flags: uninsdeletekey

[Run]
Filename: "{app}\Soul.exe"; Description: "Start Soul"; Flags: nowait postinstall skipifsilent
