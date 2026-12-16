// Inserted into [Code] by CPack. Requires ISCC /DSTATION_PKG_VERSION=…

function VersionTokenCompare(const A, B: String): Integer;
var
  I, N1, N2: Integer;
  SA, SB: String;
begin
  SA := A;
  SB := B;
  while (SA <> '') or (SB <> '') do
  begin
    I := Pos('.', SA);
    if I = 0 then
    begin
      N1 := StrToIntDef(SA, 0);
      SA := '';
    end
    else
    begin
      N1 := StrToIntDef(Copy(SA, 1, I - 1), 0);
      Delete(SA, 1, I);
    end;
    I := Pos('.', SB);
    if I = 0 then
    begin
      N2 := StrToIntDef(SB, 0);
      SB := '';
    end
    else
    begin
      N2 := StrToIntDef(Copy(SB, 1, I - 1), 0);
      Delete(SB, 1, I);
    end;
    if N1 < N2 then
    begin
      Result := -1;
      Exit;
    end;
    if N1 > N2 then
    begin
      Result := 1;
      Exit;
    end;
  end;
  Result := 0;
end;

function ProductNameMatch(const Disp: String): Boolean;
begin
  Result := (Pos('站控网管', Disp) = 1) or (Pos('Gainsat Station Control', Disp) = 1);
end;

function ScanUninstallHive(RootKey: Integer): String;
var
  Names: TArrayOfString;
  I: Integer;
  Ver, Disp: String;
  Base: String;
begin
  Result := '';
  Base := 'Software\Microsoft\Windows\CurrentVersion\Uninstall\';
  if not RegGetSubkeyNames(RootKey, Base, Names) then
    Exit;
  for I := 0 to GetArrayLength(Names) - 1 do
  begin
    if RegQueryStringValue(RootKey, Base + Names[I], 'DisplayName', Disp) and
       ProductNameMatch(Disp) then
      if RegQueryStringValue(RootKey, Base + Names[I], 'DisplayVersion', Ver) then
      begin
        Result := Ver;
        Exit;
      end;
  end;
end;

function FindInstalledDisplayVersion: String;
begin
  Result := ScanUninstallHive(HKLM64);
  if Result <> '' then Exit;
  Result := ScanUninstallHive(HKLM);
  if Result <> '' then Exit;
  Result := ScanUninstallHive(HKCU64);
  if Result <> '' then Exit;
  Result := ScanUninstallHive(HKCU);
end;

function CurrentProductExe: String;
begin
  Result := ExpandConstant('{autopf}\Gainsat Station Control\bin\AntControlAndModemNext.exe');
  if FileExists(Result) then
    Exit;
  Result := ExpandConstant('{autopf}\站控网管\bin\AntControlAndModemNext.exe');
end;

const
  StationUserDataDir = '{localappdata}\Gainsat Station Control';
  StationLegacyUserDataDir = '{localappdata}\GainStar\AntControlAndModemNext';

var
  StationUninstallKeepUserData: Boolean;

function StationUserDataRoot: String;
begin
  Result := ExpandConstant(StationUserDataDir);
end;

function StationLegacyUserDataRoot: String;
begin
  Result := ExpandConstant(StationLegacyUserDataDir);
end;

function DirHasStationIni(const Dir: String): Boolean;
begin
  Result := FileExists(Dir + '\ThisConfig.ini') or FileExists(Dir + '\AntConfig.ini');
end;

function StationHasUserData: Boolean;
begin
  Result := DirHasStationIni(StationUserDataRoot()) or
    DirHasStationIni(StationLegacyUserDataRoot());
end;

procedure StationDelTreeIfExists(const Dir: String);
begin
  if (Dir <> '') and DirExists(Dir) then
    DelTree(Dir, True, True, True);
end;

function InitializeSetup: Boolean;
var
  PrevVer, NewVer: String;
  Cmp: Integer;
  Msg: String;
begin
  Result := True;
  NewVer := '{#STATION_PKG_VERSION}';
  PrevVer := FindInstalledDisplayVersion();
  if (PrevVer = '') and (not FileExists(CurrentProductExe())) then
    Exit;
  if PrevVer = '' then
    Exit;

  Cmp := VersionTokenCompare(PrevVer, NewVer);
  if Cmp = 0 then
    Exit
  else if Cmp > 0 then
    Msg := '本机已安装版本 ' + PrevVer + '，高于当前安装包 ' + NewVer + '。' + #13#10#13#10 +
      '继续将降级并覆盖现有安装。是否仍要继续？'
  else
    Msg := '本机已安装 Gainsat Station Control ' + PrevVer + '，将升级到 ' + NewVer + '。' + #13#10#13#10 +
      '安装程序将关闭正在运行的程序并完成升级。是否继续？';

  if MsgBox(Msg, mbConfirmation, MB_YESNO or MB_DEFBUTTON1) = IDNO then
    Result := False;
end;

function InitializeUninstall(): Boolean;
var
  UserDataHint: String;
begin
  UserDataHint := StationUserDataRoot();
  if not StationHasUserData() then
  begin
    StationUninstallKeepUserData := True;
    Result := True;
    Exit;
  end;
  StationUninstallKeepUserData :=
    (MsgBox('是否保留 Gainsat Station Control 的网络与卫星配置？' + #13#10#13#10 +
      '目录：' + UserDataHint + #13#10#13#10 +
      '「是」= 保留，以后重装可继续使用' + #13#10 +
      '「否」= 删除且无法恢复',
      mbConfirmation, MB_YESNO or MB_DEFBUTTON1) = IDYES);
  Result := True;
end;

procedure CurUninstallStepChanged(CurUninstallStep: TUninstallStep);
begin
  if CurUninstallStep <> usPostUninstall then
    Exit;
  StationDelTreeIfExists(ExpandConstant('{app}'));
  if not StationUninstallKeepUserData then
  begin
    StationDelTreeIfExists(StationUserDataRoot());
    StationDelTreeIfExists(StationLegacyUserDataRoot());
  end;
end;