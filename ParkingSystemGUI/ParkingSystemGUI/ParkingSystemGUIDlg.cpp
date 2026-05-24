#include "pch.h"
#include "framework.h"
#include "ParkingSystemGUI.h"
#include "ParkingSystemGUIDlg.h"
#include "afxdialogex.h"

#include <string>
#include <sstream>
#include <unordered_map>
#include <fstream>
#include <iostream>

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

using namespace std;

// -------------------- Global in-memory structures --------------------
Node* head = nullptr;
Node* tail = nullptr;
unordered_map<int, Node*> indexMap;
const string DATA_FILE = "parking3.txt";

// -------------------- Linked list helpers --------------------
void pushBack(const Car& c) {
    Node* node = new Node(c);
    if (!head) head = tail = node;
    else { tail->next = node; node->prev = tail; tail = node; }
    indexMap[c.vno] = node;
}

bool removeNode(Node* node) {
    if (!node) return false;
    if (node->prev) node->prev->next = node->next; else head = node->next;
    if (node->next) node->next->prev = node->prev; else tail = node->prev;
    indexMap.erase(node->car.vno);
    delete node;
    return true;
}

void clearList() {
    Node* cur = head;
    while (cur) { Node* nxt = cur->next; delete cur; cur = nxt; }
    head = tail = nullptr;
    indexMap.clear();
}

// -------------------- File I/O helpers --------------------
void loadFromFile() {
    clearList();
    ifstream fin(DATA_FILE);
    if (!fin.is_open()) return;
    string line;
    while (getline(fin, line)) {
        if (line.empty()) continue;
        Car c = Car::deserialize(line);
        pushBack(c);
    }
}

bool saveToFile() {
    ofstream fout(DATA_FILE, ios::trunc);
    if (!fout.is_open()) return false;
    Node* cur = head;
    while (cur) {
        fout << cur->car.serialize() << '\n';
        cur = cur->next;
    }
    return true;
}

// -------------------- CParkingSystemGUIDlg --------------------
CParkingSystemGUIDlg::CParkingSystemGUIDlg(CWnd* pParent /*=nullptr*/)
    : CDialogEx(IDD_PARKINGSYSTEMGUI_DIALOG, pParent)
    , m_nVNo(0)
    , m_strDriver(_T(""))
    , m_dHours(0)
    , m_strTimeSlot(_T(""))
    , m_bVIP(FALSE)
{
    m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
}

void CParkingSystemGUIDlg::DoDataExchange(CDataExchange* pDX)
{
    CDialogEx::DoDataExchange(pDX);
    DDX_Text(pDX, IDC_EDIT_DRIVER, m_strDriver);
    DDX_Text(pDX, IDC_EDIT_VNO, m_nVNo);
    DDX_Text(pDX, IDC_EDIT_HOURS, m_dHours);
    DDX_Text(pDX, IDC_EDIT_TIMESLOT, m_strTimeSlot);
    DDX_Check(pDX, IDC_CHECK_VIP, m_bVIP);
    DDX_Control(pDX, IDC_LIST_CARS, m_listCars);
}

BEGIN_MESSAGE_MAP(CParkingSystemGUIDlg, CDialogEx)
    ON_WM_SYSCOMMAND()
    ON_WM_PAINT()
    ON_WM_QUERYDRAGICON()
    ON_BN_CLICKED(IDC_BTN_ADD_CAR, &CParkingSystemGUIDlg::OnBnClickedBtnAddCar)
    ON_BN_CLICKED(IDC_BTN_VIEW, &CParkingSystemGUIDlg::OnBnClickedBtnView)
    ON_BN_CLICKED(IDC_BTN_CHARGES, &CParkingSystemGUIDlg::OnBnClickedBtnCharges)
    ON_BN_CLICKED(IDC_BTN_DEPART, &CParkingSystemGUIDlg::OnBnClickedBtnDepart)
    ON_BN_CLICKED(IDC_BTN_EXIT, &CParkingSystemGUIDlg::OnBnClickedBtnExit)
END_MESSAGE_MAP()

BOOL CParkingSystemGUIDlg::OnInitDialog()
{
    CDialogEx::OnInitDialog();
    SetIcon(m_hIcon, TRUE);
    SetIcon(m_hIcon, FALSE);

    m_listCars.InsertColumn(0, _T("Car No"), LVCFMT_LEFT, 60);
    m_listCars.InsertColumn(1, _T("Driver"), LVCFMT_LEFT, 100);
    m_listCars.InsertColumn(2, _T("Hours"), LVCFMT_LEFT, 60);
    m_listCars.InsertColumn(3, _T("Time Slot"), LVCFMT_LEFT, 100);
    m_listCars.InsertColumn(4, _T("VIP"), LVCFMT_LEFT, 50);
    m_listCars.InsertColumn(5, _T("Amount"), LVCFMT_LEFT, 80);

    loadFromFile();
    OnBnClickedBtnView();

    return TRUE;
}

// -------------------- Required MFC Handlers --------------------
void CParkingSystemGUIDlg::OnSysCommand(UINT nID, LPARAM lParam)
{
    CDialogEx::OnSysCommand(nID, lParam);
}

void CParkingSystemGUIDlg::OnPaint()
{
    if (IsIconic())
    {
        CPaintDC dc(this);
        SendMessage(WM_ICONERASEBKGND, reinterpret_cast<WPARAM>(dc.GetSafeHdc()), 0);

        int cxIcon = GetSystemMetrics(SM_CXICON);
        int cyIcon = GetSystemMetrics(SM_CYICON);
        CRect rect;
        GetClientRect(&rect);
        int x = (rect.Width() - cxIcon + 1) / 2;
        int y = (rect.Height() - cyIcon + 1) / 2;
        dc.DrawIcon(x, y, m_hIcon);
    }
    else
    {
        CDialogEx::OnPaint();
    }
}

HCURSOR CParkingSystemGUIDlg::OnQueryDragIcon()
{
    return static_cast<HCURSOR>(m_hIcon);
}

// -------------------- Button Handlers --------------------
void CParkingSystemGUIDlg::OnBnClickedBtnAddCar()
{
    UpdateData(TRUE);
    Car c;
    c.driver = CT2A(m_strDriver);
    c.vno = m_nVNo;
    c.hours = m_dHours;
    c.timeslot = CT2A(m_strTimeSlot);
    c.vip = (m_bVIP != 0);

    if (indexMap.find(c.vno) != indexMap.end()) {
        AfxMessageBox(_T("Car number already parked."));
        return;
    }

    pushBack(c);
    if (!saveToFile()) AfxMessageBox(_T("Warning: failed to save to disk."));

    AfxMessageBox(_T("Arrival recorded successfully!"));

    m_strDriver = _T("");
    m_nVNo = 0;
    m_dHours = 0;
    m_strTimeSlot = _T("");
    m_bVIP = FALSE;
    UpdateData(FALSE);
    GetDlgItem(IDC_EDIT_DRIVER)->SetFocus();
    OnBnClickedBtnView();
}

void CParkingSystemGUIDlg::OnBnClickedBtnView()
{
    m_listCars.DeleteAllItems();
    int index = 0;
    Node* cur = head;
    while (cur) {
        m_listCars.InsertItem(index, CString(to_string(cur->car.vno).c_str()));
        m_listCars.SetItemText(index, 1, CString(cur->car.driver.c_str()));
        m_listCars.SetItemText(index, 2, CString(to_string(cur->car.hours).c_str()));
        m_listCars.SetItemText(index, 3, CString(cur->car.timeslot.c_str()));
        m_listCars.SetItemText(index, 4, CString(cur->car.vip ? "Yes" : "No"));

        double rate = cur->car.vip ? 20.0 : 25.0;
        double amount = cur->car.hours * rate;
        m_listCars.SetItemText(index, 5, CString(to_string(amount).c_str()));

        index++;
        cur = cur->next;
    }
}

void CParkingSystemGUIDlg::OnBnClickedBtnCharges()
{
    Node* cur = head;
    if (!cur) {
        AfxMessageBox(_T("No cars parked."));
        return;
    }

    CString allInfo;
    while (cur) {
        double rate = cur->car.vip ? 20.0 : 25.0;
        double amount = cur->car.hours * rate;
        CString line;
        line.Format(_T("Car %d | Driver: %s | Hours: %.2f | Rate: %.2f | Amount: %.2f\n"),
            cur->car.vno, CString(cur->car.driver.c_str()), cur->car.hours, rate, amount);
        allInfo += line;
        cur = cur->next;
    }

    AfxMessageBox(allInfo, MB_OK | MB_ICONINFORMATION);
}

void CParkingSystemGUIDlg::OnBnClickedBtnDepart()
{
    UpdateData(TRUE);
    int n = m_nVNo;

    auto it = indexMap.find(n);
    if (it == indexMap.end()) {
        AfxMessageBox(_T("Record not found."));
        return;
    }

    Node* node = it->second;
    double rate = node->car.vip ? 20.0 : 25.0;
    double amount = node->car.hours * rate;

    CString info;
    info.Format(_T("Departing Car:\nCar No: %d\nDriver: %s\nTotal Fee: %.2f"),
        node->car.vno, CString(node->car.driver.c_str()), amount);

    AfxMessageBox(info);

    removeNode(node);
    saveToFile();
    OnBnClickedBtnView();
}

void CParkingSystemGUIDlg::OnBnClickedBtnExit()
{
    saveToFile();
    clearList();
    EndDialog(0);
}
