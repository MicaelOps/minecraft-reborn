#ifndef EVENTS_H
#define EVENTS_H

#include <cstdint>
#include <functional>
#include <memory>
#include <set>
#include <unordered_map>
#include <utility>

namespace Minecraft {

class IEvent {
public:
    IEvent(int priority);

    virtual ~IEvent() = default;

    const int m_priority{0};
    
};

struct EventComparator {
    bool operator()(const IEvent& lhs, const IEvent& rhs) const {
        return lhs.m_priority > rhs.m_priority;
    }
};

template<typename... Args>
class EventCallback final : public IEvent {
public:

    using EventCallbackFn = std::function<bool(Args...)>;

    ~EventCallback();

    EventCallback(int priority, EventCallbackFn eventFn) : IEvent(priority), m_eventFn(std::move(eventFn)) {}

    inline bool CallCallback(Args&&... args) {
        return m_eventFn(std::forward<Args>(args)...);
    }
private:
    EventCallbackFn m_eventFn;
};

class EventManager {
public:

    EventManager() = default;

    EventManager(EventManager&) = delete;

    EventManager& operator=(EventManager&) = delete;

    template<typename... Args>
    inline void AddCallback(uint8_t id, int priority, EventCallback<Args...>::EventCallbackFn callbackFn) {
        m_eventsRegistry[id].insert(std::make_unique<EventCallback<Args...>>(priority, std::move(callbackFn)));
    }

    template<typename... Args>
    inline void CallAllCallbacks(uint8_t id, Args&&... args) {
        const auto iter = m_eventsRegistry.find(id);

        if(iter == m_eventsRegistry.end())
            return;

        for(auto& callback : iter->second) {
            static_cast<EventCallback<Args...>&>(*callback).CallCallback(args...);
        }
    }

private:
    std::unordered_map<std::uint8_t, std::multiset<std::unique_ptr<IEvent>, EventComparator>> m_eventsRegistry;

};

}

#endif