#ifndef LINEARSCAN_HPP
#define LINEARSCAN_HPP

// don't include other headfiles
#include <string>
#include <vector>
#include <set>

class Location {
public:
    // return a string that represents the location
    virtual std::string show() const = 0;
    virtual int getId() const = 0;
};

class Register : public Location {
private:
    // do whatever you want
    int id;
public:
    Register(int regId) {
        // TODO
        id = regId;
    }
    virtual std::string show() const {
        // TODO
        return "reg" + std::to_string(id);
    }
    virtual int getId() const {
        // TODO
        return id;
    }
};

class StackSlot : public Location {
public:
    StackSlot() {}
    virtual std::string show() const {
        // TODO
        return "stack";
    }
    virtual int getId() const {
        // TODO
        return -1;
    }
};

struct LiveInterval {
    int startpoint;
    int endpoint;
    Location* location = nullptr;
};

class LinearScanRegisterAllocator {
private:
    // add necessary member variables and functions here
    int R;
    std::vector<int> freeRegs;
    
    struct CompareEndpoint {
        bool operator()(const LiveInterval* a, const LiveInterval* b) const {
            return a->endpoint < b->endpoint;
        }
    };
    std::set<LiveInterval*, CompareEndpoint> active;

    void expireOldIntervals(LiveInterval& i) {
        // TODO
        auto it = active.begin();
        while (it != active.end()) {
            LiveInterval* j = *it;
            if (j->endpoint >= i.startpoint) {
                break;
            }
            freeRegs.push_back(j->location->getId());
            it = active.erase(it);
        }
    }
    void spillAtInterval(LiveInterval& i) {
        // TODO
        LiveInterval* spillCandidate = nullptr;
        if (!active.empty()) {
            spillCandidate = *active.rbegin();
        }
        
        if (spillCandidate && spillCandidate->endpoint > i.endpoint) {
            i.location = spillCandidate->location;
            spillCandidate->location = new StackSlot();
            active.erase(--active.end());
            active.insert(&i);
        } else {
            i.location = new StackSlot();
        }
    }
public:
    LinearScanRegisterAllocator(int regNum) {
        // TODO
        R = regNum;
        for (int i = regNum - 1; i >= 0; --i) {
            freeRegs.push_back(i);
        }
    }
    void linearScanRegisterAllocate(std::vector<LiveInterval>& intervalList) {
        // TODO
        for (size_t idx = 0; idx < intervalList.size(); ++idx) {
            LiveInterval& i = intervalList[idx];
            expireOldIntervals(i);
            if (!freeRegs.empty()) {
                int reg = freeRegs.back();
                freeRegs.pop_back();
                i.location = new Register(reg);
                active.insert(&i);
            } else {
                spillAtInterval(i);
            }
        }
    }
};

#endif
