class Solution {
public:
    int minimumRefill(vector<int>& plants, int capacityA, int capacityB) {
        int ARefill = 0;
        int BRefill = 0;

        int riverA = capacityA;
        int riverB = capacityB;
        int mid = plants.size() / 2;

        // for Alice
        if (plants[0] <= capacityA) {
            capacityA -= plants[0];
        }
        for (int i = 0; i < mid - 1; i++) {

            if (capacityA < plants[i + 1]) {
                ARefill++;
                capacityA = riverA;
            }

            capacityA -= plants[i + 1];
        }

        // for Bob
        if (plants[plants.size() - 1] <= capacityB) {
            capacityB -= plants[plants.size() - 1];
        }
        for (int i = plants.size() - 1; i > mid + (plants.size() % 2); i--) {
            if (capacityB < plants[i - 1]) {
                BRefill++;
                capacityB = riverB;
            }

            capacityB -= plants[i - 1];
        }

        // if odd
        if (plants.size() % 2 != 0) {
            int elem = plants[mid];

            if (capacityA == capacityB) {
                // alice will water
                if (capacityA < elem) {
                    ARefill++;
                    capacityA = riverA;
                }

                capacityA -= elem;
            } else {
                if (capacityA > capacityB) {
                    // alice will water
                    if (capacityA < elem) {
                        ARefill++;
                        capacityA = riverA;
                    }

                    capacityA -= elem;
                } else {
                    // Bob will water
                    if (capacityB < elem) {
                        BRefill++;
                        capacityB = riverB;
                    }

                    capacityB -= elem;
                }
            }
        }

        return ARefill + BRefill;
    }
};