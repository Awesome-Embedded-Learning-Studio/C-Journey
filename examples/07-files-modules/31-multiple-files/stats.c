struct ScoreSummary {
    int sum;
    int max;
    double average;
};

struct ScoreSummary summarize(int* scores, int count) {
    int sum = 0;
    for (int i = 0; i < count; i = i + 1) {
        sum = sum + scores[i];
    }

    int max = scores[0];
    for (int i = 1; i < count; i = i + 1) {
        if (scores[i] > max) {
            max = scores[i];
        }
    }

    struct ScoreSummary report;
    report.sum = sum;
    report.max = max;
    report.average = (double)sum / count;
    return report;
}
