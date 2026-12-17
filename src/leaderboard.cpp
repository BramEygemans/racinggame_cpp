
#include "Leaderboard.h"

Leaderboard::Leaderboard()
{
}

Leaderboard::Leaderboard(const Leaderboard &other)
    : m_results(other.m_results)
{
}

Leaderboard::~Leaderboard()
{
}

void Leaderboard::addResult(const RaceResult &result)
{
    if (!result.isValid())
        return;

    // Resultaten worden gerangschikt op totale racetijd.
    // De snelste tijd komt bovenaan.
    int position = 0;

    while (position < m_results.size() &&
           m_results[position].getTotalTime() <= result.getTotalTime())
    {
        ++position;
    }

    m_results.insert(position, result);
}

const QVector<RaceResult>& Leaderboard::getResults() const
{
    return m_results;
}

int Leaderboard::getResultCount() const
{
    return m_results.size();
}

void Leaderboard::clear()
{
    m_results.clear();
}
