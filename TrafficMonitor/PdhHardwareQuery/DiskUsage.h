#pragma once
#include "PdhQuery.h"
#include <mutex>

class CPdhDiskUsage : public CPdhQuery
{
public:
    CPdhDiskUsage();
    ~CPdhDiskUsage();

    // Usage (0-100) of the disk instance named diskName, e.g. "0 C:" or "_Total".
    // Falls back to "_Total", then to the first disk, when that name isn't present.
    // The disk is looked up by name on every call, not by a cached position, so it
    // recovers when the counter had no instances yet at start-up (right after boot)
    // and when disks are added or removed while running.
    bool GetDiskUsage(const std::wstring& diskName, /*out*/ int& usage);

    // Copy of the disk names seen by the latest successful query. A copy, because the
    // monitor thread refreshes the list while the settings dialog reads it.
    std::vector<CString> GetDiskNames() const;

    // 检查磁盘监控是否可用
    bool IsAvailable() const { return m_isAvailable; }

private:
    void UpdateDiskNames(const std::vector<CounterValueItem>& values);

    // 处理空闲时间
    int CalculateUtilization(double idleTime) const;

private:
    bool m_isAvailable{ false };
    mutable std::mutex m_diskNamesMutex;
    std::vector<CString> m_diskNames;  // 磁盘名称列表，按PDH返回顺序
};