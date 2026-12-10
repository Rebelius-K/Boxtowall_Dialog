#pragma once
#include <afxwin.h>     // CDialog, CWnd
#include "resource.h"   // IDD_BOXTOWALL_DIALOG, IDC_BTN_BOXTOWALL

// Класс диалогового окна. Наследует CDialog (стандартный MFC-диалог).
class CBoxToWallDialog : public CDialog
{
public:
    // Конструктор: передаём ID диалога (ресурса) базовому классу.
    CBoxToWallDialog(CWnd* pParent = nullptr) : CDialog(IDD_BOXTOWALL_DIALOG, pParent) {}

    // ID диалога в ресурсах (обязательно для MFC).
    enum { IDD = IDD_BOXTOWALL_DIALOG };

protected:
    // Обработчик нажатия кнопки «Box to Wall».
    afx_msg void OnBnClickedBoxToWall();

    // Вызывается после уничтожения окна — здесь освобождаем объект.
    virtual void PostNcDestroy();

    // Макрос, связывающий обработчики сообщений с классом.
    DECLARE_MESSAGE_MAP()
};