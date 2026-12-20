; Inno Setup script, built by the CI workflow (see .github/workflows/build.yml)
[Setup]
AppId={{5C2A7E14-9B3D-4F61-A8E2-1D07C4B95F3A}
AppName=uFx Tuner
AppVersion=0.1.0
AppPublisher=uFx
DefaultDirName={autopf}\uFx Tuner
DisableProgramGroupPage=yes
SourceDir=..
OutputDir=installer\Output
OutputBaseFilename=uFxTuner-Setup
Compression=lzma2
SolidCompression=yes
ArchitecturesAllowed=x64
ArchitecturesInstallIn64BitMode=x64
PrivilegesRequired=admin

[Types]
Name: "full"; Description: "Full installation"
Name: "custom"; Description: "Custom installation"; Flags: iscustom

[Components]
Name: "vst3"; Description: "VST3 plugin"; Types: full custom; Flags: fixed
Name: "standalone"; Description: "Standalone application"; Types: full

[Tasks]
Name: "desktopicon"; Description: "Create a desktop shortcut for the standalone app"; Components: standalone

[Files]
Source: "dist\VST3\uFx Tuner.vst3\*"; DestDir: "{commoncf64}\VST3\uFx Tuner.vst3"; Flags: recursesubdirs createallsubdirs ignoreversion; Components: vst3
Source: "dist\Standalone\uFx Tuner.exe"; DestDir: "{app}"; Flags: ignoreversion skipifsourcedoesntexist; Components: standalone

[Icons]
Name: "{autoprograms}\uFx Tuner"; Filename: "{app}\uFx Tuner.exe"; Components: standalone
Name: "{autodesktop}\uFx Tuner"; Filename: "{app}\uFx Tuner.exe"; Components: standalone; Tasks: desktopicon
