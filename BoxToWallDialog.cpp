#include "pch.h"              // обязательный первый include (PCH)
#include "BoxToWallDialog.h"  // наш класс
#include "acdocman.h"         // acDocManager — менеджер документов AutoCAD

// Внешний указатель из acrxEntryPoint.cpp (чтобы при закрытии окна его обнулить).
extern CBoxToWallDialog* g_pBoxToWallDlg;

// Таблица сообщений: какие сообщения окна каким методам соответствуют.
BEGIN_MESSAGE_MAP(CBoxToWallDialog, CDialog)
    // Нажатие кнопки IDC_BTN_BOXTOWALL → OnBnClickedBoxToWall
    ON_BN_CLICKED(IDC_BTN_BOXTOWALL, &CBoxToWallDialog::OnBnClickedBoxToWall)
END_MESSAGE_MAP()

// --- Нажата кнопка «Box to Wall» ---
void CBoxToWallDialog::OnBnClickedBoxToWall()
{
    // Проверяем, что есть активный документ и менеджер документов.
    if (acDocManager && acDocManager->curDocument())
    {
        // Отправляем команду BOXTOWALL в AutoCAD (как будто её ввели вручную).
        // Пробел в конце = «Enter», подтверждающий ввод команды.
        acDocManager->sendStringToExecute(
            acDocManager->curDocument(),
            L"BOXTOWALL ",
            true,   // активировать документ
            false,  // не закрывать неактивные документы
            false); // не эхо-выводить команду в командную строку
    }
    // Окно НЕ закрываем — оно немодальное, остаётся открытым.
}

// --- Окно уничтожено ---
void CBoxToWallDialog::PostNcDestroy()
{
    // Если это наш глобальный указатель — обнуляем его,
    // чтобы следующая команда создала окно заново.
    if (g_pBoxToWallDlg == this)
        g_pBoxToWallDlg = nullptr;

    // Базовая реализация: освобождает объект (delete this) для немодальных диалогов.
    CDialog::PostNcDestroy();
}