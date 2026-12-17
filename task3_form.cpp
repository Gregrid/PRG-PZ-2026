#include <windows.h>
#include <string>
#include <vector>

// ID элементов
#define ID_FIO    101
#define ID_PHONE  102
#define ID_EMAIL  103
#define ID_ADDR   104
#define ID_CAT    105
#define ID_GRP    106
#define ID_NAME   107
#define ID_QTY    108
#define ID_LIST   109
#define ID_SEND   110
#define ID_RESET  111
#define ID_CLEAR  112

// Список отправленных заявок (просто вектор строк)
std::vector<std::wstring> requests;

// Создать элемент окна
HWND AddCtrl(HWND hwnd, const wchar_t* cls, const wchar_t* text, int id,
             int x, int y, int w, int h, DWORD style) {
    return CreateWindowW(cls, text, WS_CHILD | WS_VISIBLE | style,
                         x, y, w, h, hwnd, (HMENU)(INT_PTR)id, NULL, NULL);
}

// Получить текст поля по ID
std::wstring GetText(HWND hwnd, int id) {
    HWND h = GetDlgItem(hwnd, id);
    int n = GetWindowTextLengthW(h);
    std::wstring s(n + 1, 0);
    GetWindowTextW(h, &s[0], n + 1);
    s.resize(n);
    return s;
}

// Проверка, что строка — целое число
bool isNumber(const std::wstring& s) {
    if (s.empty()) return false;
    for (wchar_t c : s) {
        if (c < L'0' || c > L'9') return false;
    }
    return true;
}

// Проверка e-mail на наличие '@'
bool isEmail(const std::wstring& s) {
    return s.find(L'@') != std::wstring::npos;
}

// Отправка заявки
void OnSend(HWND hwnd) {
    std::wstring fio  = GetText(hwnd, ID_FIO);
    std::wstring name = GetText(hwnd, ID_NAME);
    std::wstring mail = GetText(hwnd, ID_EMAIL);
    std::wstring qty  = GetText(hwnd, ID_QTY);

    if (fio.empty() || name.empty()) {
        MessageBoxW(hwnd, L"Заполните ФИО и Наименование!", L"Ошибка", MB_ICONWARNING);
        return;
    }
    if (!isEmail(mail)) {
        MessageBoxW(hwnd, L"E-mail должен содержать символ @", L"Ошибка", MB_ICONWARNING);
        return;
    }
    if (!isNumber(qty)) {
        MessageBoxW(hwnd, L"Количество должно быть целым числом!", L"Ошибка", MB_ICONWARNING);
        return;
    }

    // Формируем строку заявки
    std::wstring line = L"ФИО: " + fio
        + L" | Тел: " + GetText(hwnd, ID_PHONE)
        + L" | Email: " + mail
        + L" | Адрес: " + GetText(hwnd, ID_ADDR)
        + L" | Кат: " + GetText(hwnd, ID_CAT)
        + L" | Группа: " + GetText(hwnd, ID_GRP)
        + L" | Наим: " + name
        + L" | Кол-во: " + qty;

    requests.push_back(line);

    // Добавляем в ListBox на экране
    SendDlgItemMessageW(hwnd, ID_LIST, LB_ADDSTRING, 0, (LPARAM)line.c_str());

    MessageBoxW(hwnd, L"Заявка отправлена и добавлена в список!", L"Успех", MB_ICONINFORMATION);

    // Очищаем форму после успешной отправки
    SetDlgItemTextW(hwnd, ID_FIO, L"");
    SetDlgItemTextW(hwnd, ID_PHONE, L"");
    SetDlgItemTextW(hwnd, ID_EMAIL, L"");
    SetDlgItemTextW(hwnd, ID_ADDR, L"");
    SetDlgItemTextW(hwnd, ID_NAME, L"");
    SetDlgItemTextW(hwnd, ID_QTY, L"1");
    SendDlgItemMessageW(hwnd, ID_CAT, CB_SETCURSEL, 0, 0);
    SendDlgItemMessageW(hwnd, ID_GRP, CB_SETCURSEL, 0, 0);
}

// Сброс формы (с подтверждением)
void OnReset(HWND hwnd) {
    int r = MessageBoxW(hwnd, L"Сбросить все поля?", L"Подтверждение",
                        MB_YESNO | MB_ICONQUESTION);
    if (r != IDYES) return;

    SetDlgItemTextW(hwnd, ID_FIO, L"");
    SetDlgItemTextW(hwnd, ID_PHONE, L"");
    SetDlgItemTextW(hwnd, ID_EMAIL, L"");
    SetDlgItemTextW(hwnd, ID_ADDR, L"");
    SetDlgItemTextW(hwnd, ID_NAME, L"");
    SetDlgItemTextW(hwnd, ID_QTY, L"1");
    SendDlgItemMessageW(hwnd, ID_CAT, CB_SETCURSEL, 0, 0);
    SendDlgItemMessageW(hwnd, ID_GRP, CB_SETCURSEL, 0, 0);
}

// Очистить список заявок
void OnClearList(HWND hwnd) {
    requests.clear();
    SendDlgItemMessageW(hwnd, ID_LIST, LB_RESETCONTENT, 0, 0);
}

LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
    case WM_CREATE: {
        // Подписи
        AddCtrl(hwnd, L"STATIC", L"ФИО:",          0, 20, 20, 150, 20, 0);
        AddCtrl(hwnd, L"STATIC", L"Телефон:",      0, 20, 50, 150, 20, 0);
        AddCtrl(hwnd, L"STATIC", L"E-mail:",       0, 20, 80, 150, 20, 0);
        AddCtrl(hwnd, L"STATIC", L"Адрес:",        0, 20, 110, 150, 20, 0);
        AddCtrl(hwnd, L"STATIC", L"Категория:",    0, 20, 170, 150, 20, 0);
        AddCtrl(hwnd, L"STATIC", L"Группа:",       0, 20, 200, 150, 20, 0);
        AddCtrl(hwnd, L"STATIC", L"Наименование:", 0, 20, 230, 150, 20, 0);
        AddCtrl(hwnd, L"STATIC", L"Количество:",   0, 20, 260, 150, 20, 0);

        // Поля ввода
        AddCtrl(hwnd, L"EDIT", L"", ID_FIO,   180, 20,  250, 20, WS_BORDER | ES_AUTOHSCROLL);
        AddCtrl(hwnd, L"EDIT", L"", ID_PHONE, 180, 50,  250, 20, WS_BORDER | ES_AUTOHSCROLL);
        AddCtrl(hwnd, L"EDIT", L"", ID_EMAIL, 180, 80,  250, 20, WS_BORDER | ES_AUTOHSCROLL);
        AddCtrl(hwnd, L"EDIT", L"", ID_ADDR,  180, 110, 250, 50, WS_BORDER | ES_MULTILINE | WS_VSCROLL);
        AddCtrl(hwnd, L"EDIT", L"", ID_NAME,  180, 230, 250, 20, WS_BORDER | ES_AUTOHSCROLL);
        AddCtrl(hwnd, L"EDIT", L"1", ID_QTY,  180, 260, 100, 20, WS_BORDER | ES_AUTOHSCROLL);

        // Выпадающие списки
        HWND hCat = AddCtrl(hwnd, L"COMBOBOX", L"", ID_CAT, 180, 170, 250, 150,
                            CBS_DROPDOWNLIST | WS_VSCROLL);
        SendMessageW(hCat, CB_ADDSTRING, 0, (LPARAM)L"Общепит");
        SendMessageW(hCat, CB_ADDSTRING, 0, (LPARAM)L"Магазин");
        SendMessageW(hCat, CB_ADDSTRING, 0, (LPARAM)L"Склад");
        SendMessageW(hCat, CB_SETCURSEL, 0, 0);

        HWND hGrp = AddCtrl(hwnd, L"COMBOBOX", L"", ID_GRP, 180, 200, 250, 150,
                            CBS_DROPDOWNLIST | WS_VSCROLL);
        SendMessageW(hGrp, CB_ADDSTRING, 0, (LPARAM)L"Холодильное");
        SendMessageW(hGrp, CB_ADDSTRING, 0, (LPARAM)L"Тепловое");
        SendMessageW(hGrp, CB_ADDSTRING, 0, (LPARAM)L"Электромеханическое");
        SendMessageW(hGrp, CB_SETCURSEL, 0, 0);

        // Кнопки
        AddCtrl(hwnd, L"BUTTON", L"Отправить",  ID_SEND,  20, 310, 120, 30, 0);
        AddCtrl(hwnd, L"BUTTON", L"Сбросить",   ID_RESET, 160, 310, 120, 30, 0);
        AddCtrl(hwnd, L"BUTTON", L"Очистить список", ID_CLEAR, 300, 310, 140, 30, 0);

        // Список отправленных заявок
        AddCtrl(hwnd, L"LISTBOX", L"", ID_LIST, 20, 350, 440, 100,
                WS_BORDER | WS_VSCROLL | LBS_NOTIFY);
        return 0;
    }
    case WM_COMMAND:
        if (HIWORD(wp) == BN_CLICKED) {
            if (LOWORD(wp) == ID_SEND)  OnSend(hwnd);
            if (LOWORD(wp) == ID_RESET) OnReset(hwnd);
            if (LOWORD(wp) == ID_CLEAR) OnClearList(hwnd);
        }
        return 0;
    case WM_CLOSE: {
        int r = MessageBoxW(hwnd, L"Вы действительно хотите выйти?", L"Выход",
                            MB_YESNO | MB_ICONQUESTION);
        if (r == IDYES) DestroyWindow(hwnd);
        return 0;
    }
    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}

int WINAPI WinMain(HINSTANCE hInst, HINSTANCE, LPSTR, int nShow) {
    WNDCLASSW wc = { 0, WndProc, 0, 0, hInst, NULL,
                     LoadCursor(NULL, IDC_ARROW),
                     (HBRUSH)(COLOR_BTNFACE + 1), NULL, L"FormClass" };
    RegisterClassW(&wc);

    HWND hwnd = CreateWindowW(L"FormClass", L"Заявка на оборудование",
        WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX,
        CW_USEDEFAULT, CW_USEDEFAULT, 500, 520, NULL, NULL, hInst, NULL);

    ShowWindow(hwnd, nShow);
    UpdateWindow(hwnd);

    MSG m;
    while (GetMessageW(&m, NULL, 0, 0)) {
        TranslateMessage(&m);
        DispatchMessageW(&m);
    }
    return 0;
}