
#ifndef LEADERBOARD_H
#define LEADERBOARD_H

#include <QVector>
#include "RaceResult.h"

class Leaderboard
{
public:
    Leaderboard();
    Leaderboard(const Leaderboard &other);
    ~Leaderboard();

    void addResult(const RaceResult &result);

    const QVector<RaceResult>& getResults() const;

    int getResultCount() const;

    void clear();

private:
    QVector<RaceResult> m_results;
};

#endif // LEADERBOARD_H
