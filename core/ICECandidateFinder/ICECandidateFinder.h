#ifndef ICE_CANDIDATE_FINDER_H
#define ICE_CANDIDATE_FINDER_H

#include <string>
#include <vector>
#include <nice/nice.h>
#include <iostream>

class ICECandidateFinder {
public:
    ICECandidateFinder();
    ~ICECandidateFinder();

    void findICECandidates(const std::string& stunServer, uint16_t stunPort, const std::string& turnServer, uint16_t turnPort);
    
    const std::vector<std::string>& getCandidates() const;
    std::vector<std::string> getSrflxCandidates() const;

private:
    std::vector<std::string> candidates;
    NiceAgent* agent;
    GMainLoop* main_loop;

    static void candidateGatheringDone(NiceAgent *agent, guint stream_id, gpointer user_data);
};

#endif // ICE_CANDIDATE_FINDER_H