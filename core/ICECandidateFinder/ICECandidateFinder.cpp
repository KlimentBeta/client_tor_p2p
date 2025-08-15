#include "ICECandidateFinder.h"


ICECandidateFinder::ICECandidateFinder() 
    : agent(nullptr), main_loop(g_main_loop_new(NULL, FALSE)) {}


ICECandidateFinder::~ICECandidateFinder() {
    if (agent) {
        g_object_unref(agent);
    }
    if (main_loop) {
        g_main_loop_unref(main_loop);
    }
}

void ICECandidateFinder::findICECandidates(const std::string& stunServer, uint16_t stunPort, const std::string& turnServer, uint16_t turnPort) {
    if (agent) {
        g_object_unref(agent);
    }
    if (main_loop) {
        g_main_loop_unref(main_loop);
    }

    main_loop = g_main_loop_new(NULL, FALSE);
    agent = nice_agent_new(g_main_loop_get_context(main_loop), NICE_COMPATIBILITY_RFC5245);
    if (!agent) {
        std::cerr << "Failed to create NICE agent" << std::endl;
        return;
    }

    // Настройка STUN сервера
    g_object_set(G_OBJECT(agent), "stun-server", stunServer.c_str(), NULL);
    g_object_set(G_OBJECT(agent), "stun-server-port", stunPort, NULL);

    // Настройка TURN сервера
    guint stream_id = nice_agent_add_stream(agent, 1);
    if (stream_id == 0) {
        std::cerr << "Failed to add stream" << std::endl;
        return;
    }

    if (!nice_agent_set_relay_info(agent, stream_id, 1,
                                   turnServer.c_str(), turnPort,
                                   "username", "password", NICE_RELAY_TYPE_TURN_UDP)) {
        std::cerr << "Failed to set TURN relay info" << std::endl;
    }

    // Сбор кандидатов
    nice_agent_gather_candidates(agent, stream_id);

    // Подключение сигнала завершения сбора кандидатов
    g_signal_connect(agent, "candidate-gathering-done", G_CALLBACK(candidateGatheringDone), this);

    if (main_loop) {
        g_main_loop_run(main_loop);
    }
}

const char* getCandidateTypeName(NiceCandidateType type) {
    switch (type) {
        case NICE_CANDIDATE_TYPE_HOST:
            return "host";
        case NICE_CANDIDATE_TYPE_SERVER_REFLEXIVE:
            return "srflx";
        case NICE_CANDIDATE_TYPE_PEER_REFLEXIVE:
            return "prflx";
        case NICE_CANDIDATE_TYPE_RELAYED:
            return "relay";
        default:
            return "unknown";
    }
}

void ICECandidateFinder::candidateGatheringDone(NiceAgent *agent, guint stream_id, gpointer user_data) {
    ICECandidateFinder* nm = static_cast<ICECandidateFinder*>(user_data);
    GSList *candidates = nice_agent_get_local_candidates(nm->agent, stream_id, 1);

    for (GSList *i = candidates; i; i = i->next) {
        NiceCandidate *cand = (NiceCandidate *)i->data;

        // Получаем IP-адрес из NiceAddress
        char ip[INET6_ADDRSTRLEN];
        memset(ip, 0, sizeof(ip));
        nice_address_to_string(&(cand->addr), ip);

        // Получаем порт из NiceAddress
        uint16_t port = nice_address_get_port(&(cand->addr));

        // Формируем строку с информацией о кандидате
        std::string candidateInfo = "Found candidate: "
            + std::string(cand->foundation) + " type: " + getCandidateTypeName(cand->type)
            + " base IP: " + std::string(ip)
            + " port: " + std::to_string(port);

        // Выводим информацию о кандидате
        // std::cout << candidateInfo << std::endl;


        nm->candidates.push_back(candidateInfo);
    }

    g_slist_free_full(candidates, (GDestroyNotify)nice_candidate_free);
    g_main_loop_quit(nm->main_loop);
}

const std::vector<std::string>& ICECandidateFinder::getCandidates() const {
    return candidates;
}

std::vector<std::string> ICECandidateFinder::getSrflxCandidates() const {
    std::vector<std::string> srflxCandidates;
    for (const auto& candidate : candidates) {
        if (candidate.find("type: srflx") != std::string::npos) {
            srflxCandidates.push_back(candidate);
        }
    }
    return srflxCandidates;
}
