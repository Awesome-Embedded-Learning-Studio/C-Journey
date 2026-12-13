#ifndef STATS_H
#define STATS_H

struct ScoreSummary {
    int sum;
    int max;
    double average;
};

struct ScoreSummary summarize(int* scores, int count);

#endif
