Unicode true
RequestExecutionLevel user
Name "sniplite-trans ${VERSION}"
OutFile "${OUTPUT}"
SetCompressor /SOLID lzma
Icon "sniplite-trans.ico"
ShowInstDetails nevershow

!include "MUI2.nsh"
!include "LogicLib.nsh"

!define PREFERRED "D:\sniplite-trans"
!define FALLBACK "$LOCALAPPDATA\Programs\sniplite-trans"
!define MUI_FINISHPAGE_RUN "$INSTDIR\sniplite-trans.exe"
!define MUI_FINISHPAGE_RUN_NOTCHECKED
!insertmacro MUI_PAGE_DIRECTORY
!insertmacro MUI_PAGE_INSTFILES
!insertmacro MUI_PAGE_FINISH
!insertmacro MUI_LANGUAGE "English"
!insertmacro MUI_LANGUAGE "SimpChinese"

LangString Busy ${LANG_ENGLISH} "Close sniplite-trans in the selected folder, then run Setup again."
LangString Busy ${LANG_SIMPCHINESE} "请退出所选目录中运行的 sniplite-trans，然后重新安装。"
LangString Failed ${LANG_ENGLISH} "Setup could not write to $INSTDIR. Check the folder permissions and try again."
LangString Failed ${LANG_SIMPCHINESE} "安装程序无法写入 $INSTDIR。请检查目录权限后重试。"
LangString RestoreFailed ${LANG_ENGLISH} "Setup could not restore all previous files. The remaining backups are in $Stage\previous."
LangString RestoreFailed ${LANG_SIMPCHINESE} "安装程序无法恢复全部旧文件。剩余备份位于 $Stage\previous。"
LangString SetupRunning ${LANG_ENGLISH} "Another sniplite-trans installer is running. Close it before continuing."
LangString SetupRunning ${LANG_SIMPCHINESE} "另一个 sniplite-trans 安装程序正在运行。请先关闭它。"

Var Stage
Var UseDefault

Function .onInit
    ; Keep the handle open for the lifetime of Setup.
    System::Call 'kernel32::CreateMutexW(p 0, i 0, w "Local\sniplite-trans.portable-setup") p.r0 ?e'
    Pop $1
    ${If} $0 == 0
    ${OrIf} $1 == 183
        IfSilent +2
        MessageBox MB_OK|MB_ICONSTOP "$(SetupRunning)"
        SetErrorLevel 1
        Abort
    ${EndIf}

    ${If} $INSTDIR == ""
        ${If} ${FileExists} "D:\*.*"
            StrCpy $INSTDIR "${PREFERRED}"
            StrCpy $UseDefault "yes"
        ${Else}
            StrCpy $INSTDIR "${FALLBACK}"
        ${EndIf}
    ${EndIf}
FunctionEnd

Function CreateStage
    ClearErrors
    CreateDirectory "$INSTDIR"
    IfErrors failed
    GetTempFileName $Stage "$INSTDIR"
    IfErrors failed
    Delete "$Stage"
    IfErrors failed
    CreateDirectory "$Stage"
    IfErrors failed
    Return
failed:
    StrCpy $Stage ""
    SetErrors
FunctionEnd

!macro CheckWritable name
    ${If} ${FileExists} "$INSTDIR\${name}"
        ; A loaded executable, locked file or directory fails this write-open.
        System::Call 'kernel32::CreateFileW(w "$INSTDIR\${name}", i 0x40000000, i 7, p 0, i 3, i 0, p 0) p.r0 ?e'
        Pop $1
        ${If} $0 == -1
            ${If} $1 == 32
            ${OrIf} $1 == 33
                Goto busy
            ${EndIf}
            Goto failed
        ${EndIf}
        System::Call 'kernel32::CloseHandle(p r0)'
    ${EndIf}
!macroend

!macro InstallFile name
    ${If} ${FileExists} "$INSTDIR\${name}"
        Rename "$INSTDIR\${name}" "$Stage\previous\${name}"
        IfErrors rollback
    ${EndIf}
    Rename "$Stage\new\${name}" "$INSTDIR\${name}"
    IfErrors rollback
!macroend

!macro RestoreFile name
    ${IfNot} ${FileExists} "$Stage\new\${name}"
        Delete "$INSTDIR\${name}"
    ${EndIf}
    ${If} ${FileExists} "$Stage\previous\${name}"
        Rename "$Stage\previous\${name}" "$INSTDIR\${name}"
    ${EndIf}
!macroend

Section
    Call CreateStage
    ${If} ${Errors}
        ${If} $UseDefault == "yes"
        ${AndIf} $INSTDIR == "${PREFERRED}"
        ${AndIfNot} ${FileExists} "$INSTDIR\sniplite-trans.exe"
            StrCpy $INSTDIR "${FALLBACK}"
            Call CreateStage
        ${EndIf}
        IfErrors failed
    ${EndIf}

    !insertmacro CheckWritable "sniplite-trans.exe"
    !insertmacro CheckWritable "sniplite-trans.com"
    !insertmacro CheckWritable "LICENSE"
    !insertmacro CheckWritable "FORK.md"

    ClearErrors
    CreateDirectory "$Stage\previous"
    IfErrors failed
    SetOutPath "$Stage\new"
    IfErrors failed
    SetOverwrite on
    File "${PAYLOAD}\LICENSE"
    File "${PAYLOAD}\FORK.md"
    File "${PAYLOAD}\sniplite-trans.com"
    File "${PAYLOAD}\sniplite-trans.exe"
    IfErrors failed
!ifdef WITH_OCR
    ${IfNot} ${FileExists} "$INSTDIR\ocr"
        File /r "${PAYLOAD}\ocr"
        IfErrors failed
    ${EndIf}
!endif
    SetOutPath "$INSTDIR"
    !insertmacro InstallFile "LICENSE"
    !insertmacro InstallFile "FORK.md"
    !insertmacro InstallFile "sniplite-trans.com"
    !insertmacro InstallFile "sniplite-trans.exe"
!ifdef WITH_OCR
    ${If} ${FileExists} "$Stage\new\ocr"
    ${AndIfNot} ${FileExists} "$INSTDIR\ocr"
        Rename "$Stage\new\ocr" "$INSTDIR\ocr"
        IfErrors rollback
    ${EndIf}
!endif
    RMDir /r "$Stage"
    Goto done

rollback:
    ClearErrors
    !insertmacro RestoreFile "sniplite-trans.exe"
    !insertmacro RestoreFile "sniplite-trans.com"
    !insertmacro RestoreFile "FORK.md"
    !insertmacro RestoreFile "LICENSE"
    IfErrors restore_failed
failed:
    StrCpy $2 "$(Failed)"
    Goto cleanup
busy:
    StrCpy $2 "$(Busy)"
cleanup:
    SetOutPath "$TEMP"
    ${If} $Stage != ""
        RMDir /r "$Stage"
    ${EndIf}
    Goto report
restore_failed:
    StrCpy $2 "$(RestoreFailed)"
report:
    IfSilent +2
    MessageBox MB_OK|MB_ICONSTOP "$2"
    SetErrorLevel 1
    Abort
done:
SectionEnd
