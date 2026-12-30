class Solution {
public:
    int wateringPlants(vector<int>& plants, int capacity) {
        int steps = 1;
        int river = capacity;

        if (plants[0] <= capacity) {
            capacity -= plants[0];
        }

        for (int i = 0; i < plants.size() - 1; i++) {
            steps++;

            if (capacity < plants[i + 1]) {
                steps += i + 1;
                capacity = river;
                steps += i + 1;
            }

            capacity -= plants[i + 1];
        }

        return steps;
    }
};