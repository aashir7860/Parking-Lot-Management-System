#pragma once
#include "afxcmn.h" // For CListCtrl
#include <string>
#include <sstream>
#include <unordered_map>

// -------------------- Data Model --------------------
struct Car {
    int vno = 0;
    double hours = 0.0;
    std::string driver;
    std::string timeslot;
    bool vip = false;

    std::string serialize() const {
        std::ostringstream oss;
        oss << vno << ';' << driver << ';' << hours << ';' << timeslot << ';' << (vip ? '1' : '0');
        return oss.str();
    }

    static Car deserialize(const std::string& line) {
        Car c;
        std::istringstream iss(line);
        std::string token;
        if (!std::getline(iss, token, ';')) return c; c.vno = std::stoi(token);
        if (!std::getline(iss, token, ';')) return c; c.driver = token;
        if (!std::getline(iss, token, ';')) return c; c.hours = std::stod(token);
        if (!std::getline(iss, token, ';')) return c; c.timeslot = token;
        if (!std::getline(iss, token, ';')) return c; c.vip = (token == "1");
        return c;
    }
};

// -------------------- Linked List Node --------------------
struct Node {
    Car car;
    Node* prev = nullptr;
    Node* next = nullptr;
    Node(const Car& c) : car(c) {}
};

// -------------------- Global in-memory structures --------------------
extern Node* head;
extern Node* tail;
extern std::unordered_map<int, Node*> indexMap;
extern const std::string DATA_FILE;

// -------------------- Dialog Class --------------------
class CParkingSystemGUIDlg : public CDialogEx
{
public:
    CParkingSystemGUIDlg(CWnd* pParent = nullptr);

#ifdef AFX_DESIGN_TIME
    enum { IDD = IDD_PARKINGSYSTEMGUI_DIALOG };
#endif

protected:
    virtual void DoDataExchange(CDataExchange* pDX);
    virtual BOOL OnInitDialog();
    afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
    afx_msg void OnPaint();
    afx_msg HCURSOR OnQueryDragIcon();
    DECLARE_MESSAGE_MAP()

protected:
    HICON m_hIcon; // Must declare the icon here

public:
    int m_nVNo;
    CString m_strDriver;
    double m_dHours;
    CString m_strTimeSlot;
    BOOL m_bVIP;

    CListCtrl m_listCars;

    afx_msg void OnBnClickedBtnAddCar();
    afx_msg void OnBnClickedBtnView();
    afx_msg void OnBnClickedBtnCharges();
    afx_msg void OnBnClickedBtnDepart();
    afx_msg void OnBnClickedBtnExit();
};
