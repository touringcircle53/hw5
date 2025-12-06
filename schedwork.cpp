#ifndef RECCHECK
#include <set>
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <map>
#include <algorithm>
// add or remove necessary headers as you please

#endif

#include "schedwork.h"

using namespace std;

// a constant that can be used to indicate an INVALID 
// worker ID if that is useful to your implementation.
// Feel free to not use or delete.
static const Worker_T INVALID_ID = (unsigned int)-1;


// Add prototypes for any helper functions here

bool backtrackSchedule(
    const AvailabilityMatrix& avail,
    const size_t dailyNeed,
    const size_t maxShifts,
    size_t day,
    size_t slot,
    std::vector<size_t>& shiftsWorked,
    DailySchedule& sched
);

// Add your implementation of schedule() and other helper functions here

bool backtrackSchedule(
    const AvailabilityMatrix& avail,
    const size_t dailyNeed,
    const size_t maxShifts,
    size_t day,
    size_t slot,
    std::vector<size_t>& shiftsWorked,
    DailySchedule& sched
)
{
    const size_t n = avail.size(); 
    const size_t k = avail[0].size(); 

    if (day == n) { // we've reached the end withoout backtracking, therefore we haven't run into issues so the schedule is correct
        return true;
    }

    if (slot == dailyNeed) { // we filled all the slots for the day in question so we can move on to the next day
        return backtrackSchedule(avail, dailyNeed, maxShifts, day + 1, 0, shiftsWorked, sched);
    }

    for (size_t worker = 0; worker < k; ++worker) { // we test if each worker would work for this slot
        
        if (!avail[day][worker]) { // this worker isn't available this day
            continue; // we move on to next worker
        }

        if (shiftsWorked[worker] >= maxShifts) { // if they've already reached the maximum number of shifts they can work
            continue; // we move on to next worker
        }

        std::vector<Worker_T>::iterator it = std::find(sched[day].begin(), sched[day].begin() + slot, worker);
        if (it != sched[day].begin() + slot) { // the worker appears in an earlier slot, therefore we cannot make them work another slot
            continue; // we move on to next worker
        }

        sched[day][slot] = static_cast<Worker_T>(worker); // if it hasn't moved on to the next worker yet, we add this worker to this slot (tentatively)
        ++shiftsWorked[worker]; // we increase the amount of shifts worked by 1 (again, tentatively)

        if (backtrackSchedule(avail, dailyNeed, maxShifts, day, slot + 1, shiftsWorked, sched)) { // we recurse to next slot
            return true; // if each we reach the end and the schedule works, each recursion instance will return true, which will then come back to the root and return true (and giving us the valid schedule)
        }

        shiftsWorked[worker] = shiftsWorked[worker] - 1; // if we get here, that means that the next layer had returned false, and therefore this wasnt the right worker in this slot, so we remove the shift that we added
        sched[day][slot] = INVALID_ID; // and reset the slot to INVALID_ID as a placeholder
    }

    return false; // if we got through every combination and didnt achieve a valid schedule, we return false, as no worker fits here given the previous decisions, so we backtrack to said previous decisions
}

bool schedule(
    const AvailabilityMatrix& avail,
    const size_t dailyNeed,
    const size_t maxShifts,
    DailySchedule& sched
)
{
    if(avail.size() == 0U){
        return false;
    }
    sched.clear();
    // Add your code below
    size_t n = avail.size();
    size_t k = avail[0].size();

    if (dailyNeed == 0U || k == 0U || dailyNeed > k) { // some quick checks, with the last one being if the amount of workers needed per day exceeds the total amount of workers (which would require workers to work more than 1 shift per day, which isn't allowed)
        return false;
    }

    if (n*dailyNeed > k*maxShifts) { // just to check if the total required shifts are larger than the total possible shifts
        return false;
    }

    sched.assign(n, std::vector<Worker_T>(dailyNeed, INVALID_ID)); // we make the schedule with n rows and dailyNeed 'columns' (not really but kinda), where each slot is set to INVALID_ID (a placeholder)

    std::vector<size_t> shiftsWorked(k, 0U); // we create the vector that stores the amount of shifts each worker has worked

    bool scheduleIsValid = backtrackSchedule(avail, dailyNeed, maxShifts, 0, 0, shiftsWorked, sched);

    if (!scheduleIsValid) { // if there are no valid schedules, we can just clear it
        sched.clear();
    }
    return scheduleIsValid; // we then return the validity
}


