#include "memory.h"
#include <QMessageBox>
#include <QWidget>

DWORD GetProcessByName(const std::string& name)
{
    HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (snap == INVALID_HANDLE_VALUE) return 0;

    PROCESSENTRY32W pe = { sizeof(pe) };
    std::wstring wname(name.begin(), name.end());

    if (Process32FirstW(snap, &pe))
    {
        do
        {
            if (_wcsicmp(pe.szExeFile, wname.c_str()) == 0)
            {
                CloseHandle(snap);
                return pe.th32ProcessID;
            }
        } while (Process32NextW(snap, &pe));
    }
    CloseHandle(snap);
    return 0;
}

void Memory::onFirstScan()
{
    std::string procName = m_processInput->text().toStdString();
    DWORD pid = GetProcessByName(procName);

    if (!pid)
    {
        QMessageBox::critical(m_processInput->parentWidget(), "Error", "Process not found");
        return;
    }

    if (m_hProcess) CloseHandle(m_hProcess);

    m_hProcess = OpenProcess(PROCESS_VM_READ | PROCESS_QUERY_INFORMATION, FALSE, pid);

    if (!m_hProcess)
    {
        QMessageBox::critical(m_processInput->parentWidget(), "Error", "Failed to open process. Run as Administrator.");
        return;
    }

    DWORD searchValue = m_valueInput->text().toUInt();
    scanMemory(searchValue);

    m_resultsList->clear();

    if (m_matches.size() == 0)
    {
        m_resultsList->addItem("No matches found");
    }
    else if (m_matches.size() < 100)
    {
        for (const auto& match : m_matches)
        {
            m_resultsList->addItem(QString("0x%1 = %2").arg((quintptr)match.address, 0, 16).arg(match.value));
        }
    }
    else
    {
        m_resultsList->addItem(QString("Found %1 matches (too many to display, do Next Scan to filter)").arg(m_matches.size()));
    }

    m_nextScanBtn->setEnabled(m_matches.size() > 0);
}

void Memory::onNextScan()
{
    DWORD searchValue = m_valueInput->text().toUInt();
    rescanMemory(searchValue);

    m_resultsList->clear();
    if (m_matches.size() < 100)
    {
        for (const auto& match : m_matches)
        {
            m_resultsList->addItem(QString("0x%1 = %2").arg((quintptr)match.address, 0, 16).arg(match.value));
        }
    }
    else
    {
        m_resultsList->addItem(QString("Found %1 matches (too many to display)").arg(m_matches.size()));
    }
}

void Memory::scanMemory(DWORD searchValue)
{
    m_matches.clear();

    MEMORY_BASIC_INFORMATION mbi;
    LPVOID address = 0;

    while (VirtualQueryEx(m_hProcess, address, &mbi, sizeof(mbi)))
    {
        if (mbi.State == MEM_COMMIT &&
            (mbi.Protect == PAGE_READWRITE || mbi.Protect == PAGE_READONLY))
        {
            BYTE* buffer = new BYTE[mbi.RegionSize];
            SIZE_T bytesRead;

            if (ReadProcessMemory(m_hProcess, mbi.BaseAddress, buffer, mbi.RegionSize, &bytesRead))
            {
                for (SIZE_T i = 0; i < bytesRead - sizeof(DWORD); i += sizeof(DWORD))
                {
                    DWORD* pValue = (DWORD*)(buffer + i);
                    if (*pValue == searchValue)
                    {
                        MemoryMatch match;
                        match.address = (LPBYTE)mbi.BaseAddress + i;
                        match.value = *pValue;
                        m_matches.push_back(match);
                    }
                }
            }
            delete[] buffer;
        }
        // some cpu registry + 0x...
        address = (LPBYTE)mbi.BaseAddress + mbi.RegionSize;
    }
}

void Memory::rescanMemory(DWORD searchValue)
{
    std::vector<MemoryMatch> newMatches;

    for (const auto& match : m_matches)
    {
        DWORD currentValue;
        SIZE_T bytesRead;

        if (ReadProcessMemory(m_hProcess, match.address, &currentValue, sizeof(DWORD), &bytesRead))
        {
            if (currentValue == searchValue)
            {
                MemoryMatch newMatch;
                newMatch.address = match.address;
                newMatch.value = currentValue;
                newMatches.push_back(newMatch);
            }
        }
    }

    m_matches = newMatches;
}

void Memory::setUIElements(QLineEdit* processInput, QLineEdit* valueInput, QPushButton* firstScanBtn, QPushButton* nextScanBtn, QListWidget* resultsList)
{
    m_processInput = processInput;
    m_valueInput = valueInput;
    m_firstScanBtn = firstScanBtn;
    m_nextScanBtn = nextScanBtn;
    m_resultsList = resultsList;
}