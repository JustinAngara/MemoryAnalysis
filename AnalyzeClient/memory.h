#pragma once
#include <vector>
#include <windows.h>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QListWidget>
#include <QtWidgets/QPushButton>
#include <tlhelp32.h>  
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QMessageBox>

struct MemoryMatch {
    LPVOID address;
    DWORD value;
};

class Memory : public QObject  
{
    Q_OBJECT 

public:
    explicit Memory(QObject* parent = nullptr) : QObject(parent), m_hProcess(nullptr) {}

    ~Memory()
    {
        if (m_hProcess) CloseHandle(m_hProcess);
    }

    void setUIElements(QLineEdit* processInput, QLineEdit* valueInput, QPushButton* firstScanBtn, QPushButton* nextScanBtn, QListWidget* resultsList);

public slots: 
    void onFirstScan();
    void onNextScan();

private:
    HANDLE m_hProcess = nullptr;
    std::vector<MemoryMatch> m_matches;
    
    QLineEdit* m_processInput = nullptr;
    QLineEdit* m_valueInput = nullptr;
    QPushButton* m_firstScanBtn = nullptr;
    QPushButton* m_nextScanBtn = nullptr;
    QListWidget* m_resultsList = nullptr;

    void scanMemory(DWORD searchValue);
    void rescanMemory(DWORD searchValue);
};