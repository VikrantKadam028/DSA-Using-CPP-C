class Solution {
public:
    int minimumBuckets(string hamsters) {
        int dotCnt = 0;

        for (char c : hamsters) {
            if (c == '.') {
                dotCnt++;
            }
        }

        int cnt = 0;

        for (int i = 0; i < hamsters.length(); i++) {
            if (hamsters[i] == 'H') {
                if (i == 0) {
                    if (hamsters[i + 1] == '.') {
                        hamsters[i + 1] = 'F';

                    } else {
                        return -1;
                    }
                }

                if (i == hamsters.length() - 1) {
                    if (hamsters[i - 1] == '.' || hamsters[i - 1] == 'F') {
                        if (hamsters[i - 1] == '.') {
                            hamsters[i - 1] = 'F';
                        }
                    } else {
                        return -1;
                    }
                }

                if (0 < i && i < hamsters.length() - 1) {
                    if (hamsters[i - 1] == 'H' && hamsters[i + 1] == 'H') {
                        return -1;
                    }
                    if (hamsters[i - 1] == '.' && hamsters[i + 1] == '.') {
                        hamsters[i + 1] = 'F';
                    } else if (hamsters[i - 1] == 'F' ||
                               hamsters[i + 1] == 'F') {
                        continue;
                    } else if (hamsters[i - 1] == '.' &&
                               hamsters[i + 1] == 'H') {
                        hamsters[i - 1] = 'F';
                    } else if (hamsters[i - 1] == 'H' &&
                               hamsters[i + 1] == '.') {
                        hamsters[i + 1] = 'F';
                    }
                }
            }
        }

        for (char c : hamsters) {
            if (c == 'F') {
                cnt++;
            }
        }

        if (cnt == 0) {
            if (dotCnt == hamsters.length()) {
                return 0;
            } else {
                return -1;
            }
        }

        return cnt;
    }
};