struct ScoreSummary {
    int sum;
    int max;
    double average;
};

struct ScoreSummary summarize(int* scores, int count) {
    struct ScoreSummary result = {0, scores[0], 0.0};

    for (int i = 0; i < count; i++) {
        result.sum += scores[i];
        if (scores[i] > result.max) {
            result.max = scores[i];
        }
    }

    result.average = (double)result.sum / count;

    return result;
}
