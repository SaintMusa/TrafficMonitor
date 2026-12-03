#include "stdafx.h"
#include "DiskUsage.h"
#include <algorithm>
#include <cmath>

CPdhDiskUsage::CPdhDiskUsage()
    : CPdhQuery(_T("\\PhysicalDisk(*)\\% Idle Time"))
{
    m_isAvailable = Initialize();
    if (m_isAvailable)
    {
        // 预热：触发PDH内部初始化（首次QueryValues会填充实例列表）
        std::vector<CounterValueItem> values;
        QueryValues(values);
        if (QueryValues(values))
            UpdateDiskNames(values);
    }
}

CPdhDiskUsage::~CPdhDiskUsage()
{
}

std::vector<CString> CPdhDiskUsage::GetDiskNames() const
{
    std::lock_guard<std::mutex> lock(m_diskNamesMutex);
    return m_diskNames;
}

void CPdhDiskUsage::UpdateDiskNames(const std::vector<CounterValueItem>& values)
{
    std::lock_guard<std::mutex> lock(m_diskNamesMutex);
    m_diskNames.clear();
    for (const auto& item : values)
        m_diskNames.push_back(CString(item.name.c_str()));
}

int CPdhDiskUsage::CalculateUtilization(double idleTime) const
{
    // 关键处理：NVMe/RAID等多队列磁盘的空闲时间可能 >100%
    // 例如: 4队列磁盘空闲时间=400% → 实际空闲=100% → 利用率=0%
    if (idleTime > 100.0)
        idleTime = 100.0;

    // 确保范围在0-100
    idleTime = (std::max)(0.0, (std::min)(100.0, idleTime));

    // 利用率 = 100% - 空闲时间
    double utilization = 100.0 - idleTime;
    return static_cast<int>(utilization + 0.5); // 四舍五入
}

bool CPdhDiskUsage::GetDiskUsage(const std::wstring& diskName, int& usage)
{
    usage = 0;
    // Adding the counter can fail during boot, before Windows has registered the disk
    // counters, so keep retrying instead of giving up for the whole session.
    if (!m_isAvailable)
        m_isAvailable = Initialize();
    if (!m_isAvailable)
        return false;

    std::vector<CounterValueItem> values;
    if (!QueryValues(values) || values.empty())
        return false;
    UpdateDiskNames(values);

    auto findByName = [&](const std::wstring& name) -> const CounterValueItem*
    {
        for (const auto& item : values)
        {
            if (item.name == name)
                return &item;
        }
        return nullptr;
    };
    const CounterValueItem* disk = findByName(diskName);
    if (disk == nullptr)
        disk = findByName(L"_Total");
    if (disk == nullptr)
        disk = &values.front();

    usage = CalculateUtilization(disk->value);
    return true;
}
