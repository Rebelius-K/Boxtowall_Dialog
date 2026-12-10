#include "pch.h"
#include "rxregsvc.h"      // API ядра ObjectARX: AcRx, acrxEntryPoint, acrxGetApiVersion
#include "aced.h"          // API редактора AutoCAD: acedRegCmds (регистрация команд)
#include "dbapserv.h"      // сервис базы данных (полезно почти в любом плагине)
#include "BoxToWallDialog.h" // наш класс диалогового окна

// Глобальный указатель на созданное окно.
// nullptr = окно ещё не создано; иначе окно существует и его можно показать повторно,
// не создавая второе.
CBoxToWallDialog* g_pBoxToWallDlg = nullptr;

// --- Тестовая команда MYHELLO ---
// Просто печатает строку в командную строку AutoCAD.
void MyHelloCommand()
{
    // AFX_MANAGE_STATE переключает «модульное состояние» MFC на наш .arx:
    // без этого MFC ищет ресурсы (диалоги, строки) в acad.exe, а не в плагине.
    AFX_MANAGE_STATE(AfxGetStaticModuleState());

    acutPrintf(L"\nПривет из ObjectARX 2026!");
}

// --- Команда BoxToWallDialog: показать окно ---
void ShowBoxToWallDialog()
{
    // То же переключение MFC-состояния — критично для диалога ниже.
    AFX_MANAGE_STATE(AfxGetStaticModuleState());

    acutPrintf(L"\nBoxToWallDialog: открываем окно...");

    // Если окно уже создано и существует — просто показываем его поверх.
    if (g_pBoxToWallDlg && ::IsWindow(g_pBoxToWallDlg->GetSafeHwnd()))
    {
        g_pBoxToWallDlg->ShowWindow(SW_SHOW);
        g_pBoxToWallDlg->SetForegroundWindow();
        return;
    }

    // Создаём новый объект окна в куче (new), чтобы он жил после выхода из команды.
    g_pBoxToWallDlg = new CBoxToWallDialog();

    // Create создаёт НЕМОДАЛЬНОЕ окно из ресурса IDD_BOXTOWALL_DIALOG.
    // В отличие от DoModal(), оно не блокирует AutoCAD и не закрывается само.
    if (!g_pBoxToWallDlg->Create(IDD_BOXTOWALL_DIALOG, nullptr))
    {
        acutPrintf(L"\nBoxToWallDialog: не удалось создать окно");
        delete g_pBoxToWallDlg;
        g_pBoxToWallDlg = nullptr;
        return;
    }

    // Показываем созданное окно.
    g_pBoxToWallDlg->ShowWindow(SW_SHOW);
}

// --- Точка входа .arx-модуля ---
// AutoCAD вызывает эту функцию при загрузке (kInitAppMsg) и выгрузке (kUnloadAppMsg).
extern "C" AcRx::AppRetCode acrxEntryPoint(AcRx::AppMsgCode msg, void* pkt)
{
    // Переключаем MFC на ресурсы нашего .arx.
    AFX_MANAGE_STATE(AfxGetStaticModuleState());

    switch (msg)
    {
    case AcRx::kInitAppMsg: // плагин загружается
        // Разрешаем выгрузку приложения и работу в MDI-режиме AutoCAD.
        acrxDynamicLinker->unlockApplication(pkt);
        acrxRegisterAppMDIAware(pkt);

        // Инициализируем MFC для нашего плагина (без этого CDialog не работает).
        AfxWinInit(::GetModuleHandle(nullptr), nullptr, ::GetCommandLine(), 0);

        // Регистрируем команду MYHELLO (глобальное имя, локализованное имя, обработчик).
        acedRegCmds->addCommand(L"MY_COMMANDS", L"MYHELLO", L"MYHELLO",
            ACRX_CMD_MODAL, MyHelloCommand);

        // Регистрируем команду BoxToWallDialog, открывающую окно.
        acedRegCmds->addCommand(L"MY_COMMANDS", L"BoxToWallDialog", L"BoxToWallDialog",
            ACRX_CMD_MODAL, ShowBoxToWallDialog);
        break;

    case AcRx::kUnloadAppMsg: // плагин выгружается
        // Закрываем окно, если оно открыто, и обнуляем указатель.
        if (g_pBoxToWallDlg)
        {
            g_pBoxToWallDlg->DestroyWindow();
            g_pBoxToWallDlg = nullptr;
        }
        // Удаляем группу команд из AutoCAD.
        acedRegCmds->removeGroup(L"MY_COMMANDS");
        break;
    }
    return AcRx::kRetOK;
}