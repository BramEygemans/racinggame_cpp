
#include "RaceResult.h"

RaceResult::RaceResult()
    : m_carName("Unknown"),
    m_laps(0),
    m_totalTime(0),
    m_bestLapTime(0)
{
}

RaceResult::RaceResult(const QString &carName, int laps,
                       qint64 totalTime, qint64 bestLapTime)
    : m_carName(carName),
    m_laps(laps),
    m_totalTime(totalTime),
    m_bestLapTime(bestLapTime)
{
}

RaceResult::RaceResult(const RaceResult &other)
    : m_carName(other.m_carName),
    m_laps(other.m_laps),
    m_totalTime(other.m_totalTime),
    m_bestLapTime(other.m_bestLapTime)
{
}

RaceResult::~RaceResult()
{
}

QString RaceResult::getCarName() const
{
    return m_carName;
}

int RaceResult::getLaps() const
{
    return m_laps;
}

qint64 RaceResult::getTotalTime() const
{
    return m_totalTime;
}

qint64 RaceResult::getBestLapTime() const
{
    return m_bestLapTime;
}

void RaceResult::setCarName(const QString &carName)
{
    this->m_carName = carName;
}

void RaceResult::setLaps(int laps)
{
    this->m_laps = laps;
}

void RaceResult::setTotalTime(qint64 totalTime)
{
    this->m_totalTime = totalTime;
}

void RaceResult::setBestLapTime(qint64 bestLapTime)
{
    this->m_bestLapTime = bestLapTime;
}
