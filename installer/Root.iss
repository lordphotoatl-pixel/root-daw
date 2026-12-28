; Makes Root-Setup.exe from the files in the Root folder that the Build workflow puts together.
#ifndef Version
  #define Version "0.0.0"
#endif

[Setup]
AppId={{7C1D5B0E-52A4-4B0F-9C53-6E0B6A3F81D2}
AppName=Root
AppVersion={#Version}
AppVerName=Root {#Version}
AppPublisher=Shenaniganz
VersionInfoVersion={#Version}
DefaultDirName={autopf}\Root
DisableProgramGroupPage=yes
DisableDirPage=auto
; For one person, without asking for the administrator, unless they choose otherwise.
PrivilegesRequired=lowest
PrivilegesRequiredOverridesAllowed=dialog commandline
ArchitecturesAllowed=x64compatible
ArchitecturesInstallIn64BitMode=x64compatible
MinVersion=10.0
LicenseFile=..\LICENSE
SetupIconFile=..\assets\icon\root.ico
UninstallDisplayIcon={app}\Root.exe
WizardStyle=modern
Compression=lzma2/max
SolidCompression=yes
ChangesAssociations=yes
OutputDir=..
OutputBaseFilename=Root-Setup

[Tasks]
Name: desktopicon; Description: "Put Root on the desktop"; Flags: unchecked

[Files]
Source: "..\Root\*"; DestDir: "{app}"; Flags: ignoreversion
Source: "..\Root\Licences\*"; DestDir: "{app}\Licences"; Flags: ignoreversion
; Where other DAWs look for plugins: for everyone, or for this person only.
Source: "..\Root\Root Bridge.vst3\*"; DestDir: "{autocf64}\VST3\Root Bridge.vst3"; Flags: ignoreversion recursesubdirs

[Icons]
Name: "{autoprograms}\Root"; Filename: "{app}\Root.exe"
Name: "{autodesktop}\Root"; Filename: "{app}\Root.exe"; Tasks: desktopicon

[Registry]
Root: HKA; Subkey: "Software\Classes\.root"; ValueType: string; ValueData: "RootAudio.Song"; Flags: uninsdeletevalue
Root: HKA; Subkey: "Software\Classes\RootAudio.Song"; ValueType: string; ValueData: "Root song"; Flags: uninsdeletekey
Root: HKA; Subkey: "Software\Classes\RootAudio.Song\DefaultIcon"; ValueType: string; ValueData: "{app}\Root.exe,0"
Root: HKA; Subkey: "Software\Classes\RootAudio.Song\shell\open\command"; ValueType: string; ValueData: """{app}\Root.exe"" ""%1"""

[Run]
Filename: "{app}\Root.exe"; Description: "Start Root"; Flags: nowait postinstall skipifsilent
Filename: "{app}\GUIDE.txt"; Description: "Read the guide"; Flags: postinstall shellexec skipifsilent unchecked
