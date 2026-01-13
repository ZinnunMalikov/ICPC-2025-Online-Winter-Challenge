/*
    Author: Zinnun Malikov
    Date: January 7, 2026
    Contest: ICPC 2025 Online Winter Challenge
*/
#include <bits/stdc++.h>
using namespace std;

int main() {
    struct InpFlow {
        int idx, grp_a, leaf_a, grp_b, leaf_b;
    };
    struct OutFlow {
        int spine_a, link_a, oxc, spine_b, link_b;
    };
    struct Port {
        int grp, spine, link;
    };

    // ifstream cin("data.in");

    int N, S, L, M, K, P;
    cin >> N >> S >> L >> M >> K >> P;
    int R = N*K*(S/P);

    vector<int> spine_planes(S), oxc_planes(M);
    for (int s = 0; s < S; s++) spine_planes[s] = floor(s*P/S);
    for (int m = 0; m < M; m++) oxc_planes[m] = floor(m*P/M);

    vector<vector<Port>> port_info(M, vector<Port>(R));
    for (int m = 0; m < M; m++) {
        for (int r = 0; r < R; r++) {
            port_info[m][r].grp = floor(r/(K*(S/P)));
            port_info[m][r].spine = floor((r % (K*(S/P)))/K) + floor((m/(M/P))*S/P);
            port_info[m][r].link = r % K;
        }
    }

    int T = 5;
    while (T--) {
        int Q; cin >> Q;
        vector<OutFlow> paths(Q, {-1,-1,-1,-1,-1});

        vector<vector<int>> oxc_ports(M, vector<int>(R, -1));
        map<pair<int,int>, vector<InpFlow>> flow_pairs;
        vector<InpFlow> flows(Q);
        for (int q = 0; q < Q; q++) {
            int ga, la, gb, lb;
            cin >> ga >> la >> gb >> lb;
            flows[q] = {q, ga, la, gb, lb};
            flow_pairs[{ga, gb}].push_back(flows[q]);
        }

        vector<pair<int, pair<int,int>>> grp_sizes;
        for (auto &fp : flow_pairs) {
            grp_sizes.push_back({(int) fp.second.size(), fp.first});
        }
        sort(grp_sizes.rbegin(), grp_sizes.rend());
        
        vector<int> used_ports(M);
        vector<vector<int>> spine_load(S, vector<int>(K));

        // greedy solution to assign to highest freq group pair and least load
        for (auto &p : grp_sizes) {
            int grpA = p.second.first, grpB = p.second.second;
            auto &grp_flows = flow_pairs[{grpA, grpB}];
            for (auto &flow : grp_flows) {
                for (int oxc_id = 0; oxc_id < M; oxc_id++) {
                    if (used_ports[oxc_id] + 2 > R) continue;

                    int port1 = -1, best1 = INT_MAX;
                    for (int r = 0; r < R; r++) {
                        if (port_info[oxc_id][r].grp != grpA) continue;
                        if (oxc_ports[oxc_id][r] != -1) continue;

                        int s = port_info[oxc_id][r].spine;
                        int k = port_info[oxc_id][r].link;

                        if (spine_load[s][k] < best1) {
                            best1 = spine_load[s][k];
                            port1 = r;
                        }
                    }
                    if (port1 == -1) continue;

                    int port2 = -1, best2 = INT_MAX;
                    for (int r = 0; r < R; r++) {
                        if (port_info[oxc_id][r].grp != grpB) continue;
                        if (oxc_ports[oxc_id][r] != -1) continue;

                        int s = port_info[oxc_id][r].spine;
                        int k = port_info[oxc_id][r].link;

                        if (spine_load[s][k] < best2) {
                            best2 = spine_load[s][k];
                            port2 = r;
                        }
                    }
                    if (port2 == -1) continue;

                    oxc_ports[oxc_id][port1] = port2; oxc_ports[oxc_id][port2] = port1;
                    int x = port_info[oxc_id][port1].spine; int kx = port_info[oxc_id][port1].link;
                    int y = port_info[oxc_id][port2].spine; int ky = port_info[oxc_id][port2].link;
                    int m = oxc_id;
                    spine_load[x][kx]++; spine_load[y][ky]++;

                    paths[flow.idx] = {x, kx, m, y, ky};
                    used_ports[oxc_id] += 2;
                    break;
                }
            }
        }

        for (int m = 0; m < M; m++) {
            for (int r = 0; r < R; r++) {
                cout << oxc_ports[m][r] << " ";
            }
            cout << "\n";
        }

        for (auto &path : paths) {
            cout << path.spine_a << " " << path.link_a << " " << path.oxc << " " << path.spine_b << " " << path.link_b << "\n";
        }
    }

    return 0;
}
