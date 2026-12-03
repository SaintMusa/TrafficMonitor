#pragma once
#include <Pdh.h>
#include <PdhMsg.h>

class CPdhQuery
{
public:
    CPdhQuery(LPCTSTR _fullCounterPath);
    virtual ~CPdhQuery();

protected:
    //Opens the query and adds the counter. Returns false (and can be called again later) when the counter isn't available.
    bool Initialize();
    //Initialize() if that hasn't succeeded yet, retried at most every INIT_RETRY_INTERVAL_MS. Every read starts with this.
    bool EnsureInitialized();
    //Override to add more counters to the same query. Called by Initialize(), so a retry adds them again too.
    virtual bool AddExtraCounters() { return true; }
    bool QueryValue(double& value);
    struct CounterValueItem
    {
        std::wstring name;
        double value{};
    };
    bool QueryValues(std::vector<CounterValueItem>& values);

protected:
    HQUERY query = nullptr;
    HCOUNTER counter = nullptr;
    bool isInitialized = false;
    CString fullCounterPath;

private:
    static const ULONGLONG INIT_RETRY_INTERVAL_MS = 10000;
    ULONGLONG nextInitRetryTick = 0;
};
