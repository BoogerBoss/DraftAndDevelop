; M7 the beta's installer (Inno Setup 6). tools\package\package.bat builds the game and runs this when Inno Setup is
; installed; by hand: ISCC.exe /DGameDir=<repo>\build\package\Windows tools\package\football.iss
; The game is the packaged build as BuildCookRun archives it (Football.exe, the Football folder with its paks and
; FootballData beside the project). Saves, settings and crash reports live in Documents\Football, so an uninstall or a
; reinstall keeps them. Nothing here goes online.

#ifndef GameDir
  #define GameDir "..\..\build\package\Windows"
#endif
#ifndef OutDir
  #define OutDir "..\..\build\installer"
#endif
#define AppName "Football"
#define AppVersion "0.7.0-beta"

[Setup]
; a fixed id: a later beta installs over this one
AppId={{5C3E2B7A-6F1D-4E8B-9A42-7D0C6B1E2F93}
AppName={#AppName}
AppVersion={#AppVersion}
AppVerName={#AppName} {#AppVersion}
DefaultDirName={autopf}\{#AppName}
DefaultGroupName={#AppName}
DisableProgramGroupPage=yes
PrivilegesRequired=lowest
PrivilegesRequiredOverridesAllowed=dialog
ArchitecturesAllowed=x64compatible
ArchitecturesInstallIn64BitMode=x64compatible
OutputDir={#OutDir}
OutputBaseFilename=Football-{#AppVersion}-setup
Compression=lzma2/max
SolidCompression=yes
WizardStyle=modern
UninstallDisplayIcon={app}\Football.exe

[Tasks]
Name: "desktopicon"; Description: "{cm:CreateDesktopIcon}"; GroupDescription: "{cm:AdditionalIcons}"; Flags: unchecked

[Files]
Source: "{#GameDir}\*"; DestDir: "{app}"; Flags: ignoreversion recursesubdirs createallsubdirs

[Icons]
Name: "{group}\{#AppName}"; Filename: "{app}\Football.exe"
Name: "{group}\Uninstall {#AppName}"; Filename: "{uninstallexe}"
Name: "{autodesktop}\{#AppName}"; Filename: "{app}\Football.exe"; Tasks: desktopicon

[Run]
; Unreal's prerequisites (the Visual C++ runtime), staged by -prereqs; quiet, and skipped when absent
Filename: "{app}\Engine\Extras\Redist\en-us\UEPrereqSetup_x64.exe"; Parameters: "/quiet /norestart"; StatusMsg: "Installing the runtime libraries..."; Flags: skipifdoesntexist waituntilterminated
Filename: "{app}\Football.exe"; Description: "{cm:LaunchProgram,{#AppName}}"; Flags: nowait postinstall skipifsilent

[UninstallDelete]
; only what the game writes inside its own folder (logs, the engine's own crash folder); Documents\Football stays
Type: filesandordirs; Name: "{app}\Football\Saved"
