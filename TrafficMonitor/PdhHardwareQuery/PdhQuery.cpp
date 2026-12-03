#include "stdafx.h"
#include "PdhQuery.h"

CPdhQuery::CPdhQuery(LPCTSTR _fullCounterPath)
    : fullCounterPath(_fullCounterPath)
{
    //Derived classes call Initialize() at the end of their own constructor: a virtual call made here
    //would not reach their AddExtraCounters() override yet.
}

CPdhQuery::~CPdhQuery()
{
    //关闭查询
    if (query != nullptr)
        PdhCloseQuery(query);
}

bool CPdhQuery::Initialize()
{
    if (isInitialized)
        return true;

    PDH_STATUS status;
    //打开查询
    status = PdhOpenQuery(NULL, NULL, &query);
    if (status != ERROR_SUCCESS)
    {
        query = nullptr;
        return false;
    }

    //添加计数器
    status = PdhAddCounter(query, fullCounterPath.GetString(), NULL, &counter);
    //先调用PdhAddCounter，如果失败使用PdhAddEnglishCounter再试一次
    if (status != ERROR_SUCCESS)
        status = PdhAddEnglishCounter(query, fullCounterPath.GetString(), NULL, &counter);
    if (status != ERROR_SUCCESS || !AddExtraCounters())
    {
        PdhCloseQuery(query);
        query = nullptr;
        return false;
    }

    //初始化计数器
    PdhCollectQueryData(query);
    isInitialized = true;
    return true;
}

bool CPdhQuery::EnsureInitialized()
{
    if (isInitialized)
        return true;
    //Counters can be missing for a while after boot, before Windows has registered them. Retry, but not on
    //every read: on a machine that never has this counter, adding it would be wasted work every second.
    ULONGLONG now = GetTickCount64();
    if (now < nextInitRetryTick)
        return false;
    nextInitRetryTick = now + INIT_RETRY_INTERVAL_MS;
    return Initialize();
}

bool CPdhQuery::QueryValue(double& value)
{
    if (!EnsureInitialized())
        return false;

    //更新数据
    PdhCollectQueryData(query);
    PDH_FMT_COUNTERVALUE pdhValue;
    DWORD dwValue;
    PDH_STATUS status = PdhGetFormattedCounterValue(counter, PDH_FMT_DOUBLE, &dwValue, &pdhValue);
    if (status != ERROR_SUCCESS)
    {
        return false;
    }
    value = pdhValue.doubleValue;
    return true;
}

bool CPdhQuery::QueryValues(std::vector<CounterValueItem>& values)
{
    values.clear();
    if (!EnsureInitialized())
        return false;

    //更新数据
    PdhCollectQueryData(query);
    DWORD dwBufferSize = 0;         // Size of the pItems buffer
    DWORD dwItemCount = 0;          // Number of items in the pItems buffer
    PDH_STATUS status = PdhGetFormattedCounterArray(counter, PDH_FMT_DOUBLE, &dwBufferSize, &dwItemCount, nullptr);
    if (status != PDH_MORE_DATA)
        return false;

    //vector frees the buffer on every return path
    std::vector<BYTE> buffer(dwBufferSize);
    auto pItems = reinterpret_cast<PDH_FMT_COUNTERVALUE_ITEM*>(buffer.data());
    status = PdhGetFormattedCounterArray(counter, PDH_FMT_DOUBLE, &dwBufferSize, &dwItemCount, pItems);
    if (status != ERROR_SUCCESS)
        return false;

    for (DWORD i = 0; i < dwItemCount; i++)
    {
        CounterValueItem value_item;
        value_item.name = pItems[i].szName;
        value_item.value = pItems[i].FmtValue.doubleValue;
        values.push_back(value_item);
    }
    return true;
}
