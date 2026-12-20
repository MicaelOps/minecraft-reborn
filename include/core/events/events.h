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

    explicit IEvent(int priority) : m_priority(priority) {}
    virtual ~IEvent() = default;

    const int m_priority{0};
    
};

struct EventComparator {
    bool operator()(const std::unique_ptr<IEvent>& lhs, const std::unique_ptr<IEvent>& rhs) const {
        return lhs->m_priority > rhs->m_priority;
    }
};

template<typename... Args>
class EventCallback final : public IEvent {
public:

    using EventCallbackFn = std::function<void(Args...)>;

    ~EventCallback();

    EventCallback(int priority, EventCallbackFn eventFn) : IEvent(priority), m_eventFn(std::move(eventFn)) {}

    inline void CallCallback(Args... args) {
        m_eventFn(std::forward<Args>(args)...);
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
            static_cast<EventCallback<Args...>&>(*callback).CallCallback(std::forward<Args>(args)...);
        }
    }

private:
    std::unordered_map<std::uint8_t, std::multiset<std::unique_ptr<IEvent>, EventComparator>> m_eventsRegistry;

};

template<typename... Args>
EventCallback<Args...>::~EventCallback() {}

}

#endif