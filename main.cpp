
#include <bits/stdc++.h>
using namespace std;

struct Agent {
    string id;
    int performanceScore;
    int seniorityMonths;
    int targetAchievedPercent;
    int activeClients;

    double normPerformance, normSeniority, normTarget, normClients;
    double finalScore = 0.0;
};

struct Allocation {
    string id;
    int assignedDiscount;
    string justification;
};

void normalize(vector<Agent>& agents) {
    int maxPerf = 1, maxSen = 1, maxTarget = 1, maxClients = 1;

    for (auto& agent : agents) {
        maxPerf = max(maxPerf, agent.performanceScore);
        maxSen = max(maxSen, agent.seniorityMonths);
        maxTarget = max(maxTarget, agent.targetAchievedPercent);
        maxClients = max(maxClients, agent.activeClients);
    }

    for (auto& agent : agents) {
        agent.normPerformance = agent.performanceScore / (double)maxPerf;
        agent.normSeniority = agent.seniorityMonths / (double)maxSen;
        agent.normTarget = agent.targetAchievedPercent / (double)maxTarget;
        agent.normClients = agent.activeClients / (double)maxClients;
    }
}

void calculateScores(vector<Agent>& agents, double w1, double w2, double w3, double w4) {
    for (auto& agent : agents) {
        agent.finalScore =
            w1 * agent.normPerformance +
            w2 * agent.normTarget +
            w3 * agent.normSeniority +
            w4 * agent.normClients;
    }
}

string generateJustification(const Agent& a) {
    if (a.performanceScore > 85 && a.seniorityMonths > 12)
        return "Consistently high performance and long-term contribution";
    if (a.performanceScore > 70)
        return "Good performance and active client handling";
    if (a.targetAchievedPercent > 60)
        return "Moderate performance with potential for growth";
    return "Basic allocation based on available metrics";
}

vector<Allocation> allocateDiscounts(int totalKitty, vector<Agent>& agents) {
    normalize(agents);
    calculateScores(agents, 0.35, 0.25, 0.2, 0.2);

    double totalScore = 0.0;
    for (auto& agent : agents) totalScore += agent.finalScore;

    vector<Allocation> result;
    int totalAssigned = 0;

    for (size_t i = 0; i < agents.size(); ++i) {
        int discount = round((agents[i].finalScore / totalScore) * totalKitty);
        totalAssigned += discount;
        result.push_back({agents[i].id, discount, generateJustification(agents[i])});
    }

    int diff = totalKitty - totalAssigned;
    if (diff != 0 && !result.empty())
        result[0].assignedDiscount += diff;

    return result;
}

void printAllocations(const vector<Allocation>& allocations, int kitty) {
    int total = 0;
    cout << "{\n  \"allocations\": [\n";
    for (size_t i = 0; i < allocations.size(); ++i) {
        const auto& a = allocations[i];
        cout << "    {\n";
        cout << "      \"id\": \"" << a.id << "\",\n";
        cout << "      \"assignedDiscount\": " << a.assignedDiscount << ",\n";
        cout << "      \"justification\": \"" << a.justification << "\"\n";
        cout << "    }";
        if (i < allocations.size() - 1) cout << ",";
        cout << "\n";
        total += a.assignedDiscount;
    }
    cout << "  ],\n";
    cout << "  \"summary\": {\n";
    cout << "    \"totalAllocated\": " << total << ",\n";
    cout << "    \"remainingKitty\": " << (kitty - total) << "\n";
    cout << "  }\n}" << endl;
}

void runSample() {
    int siteKitty = 10000;
    vector<Agent> agents = {
        {"A1", 90, 18, 85, 12},
        {"A2", 70, 6, 60, 8}
    };

    auto result = allocateDiscounts(siteKitty, agents);
    printAllocations(result, siteKitty);
}

int main() {
    runSample();
    return 0;
}
