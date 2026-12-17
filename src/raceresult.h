
#ifndef RACERESULT_H
#define RACERESULT_H

#include <QString>

class RaceResult
{
public:
    RaceResult();
    RaceResult(const QString &carName, int laps,
               qint64 totalTime, qint64 bestLapTime);

    RaceResult(const RaceResult &other);
    ~RaceResult();

    QString getCarName() const;
    int getLaps() const;
    qint64 getTotalTime() const;
    qint64 getBestLapTime() const;

    void setCarName(const QString &carName);
    void setLaps(int laps);
    void setTotalTime(qint64 totalTime);
    void setBestLapTime(qint64 bestLapTime);

    // Inline functie
    bool isValid() const
    {
        return m_laps > 0 && m_totalTime > 0;
    }

private:
    QString m_carName;
    int m_laps;
    qint64 m_totalTime;
    qint64 m_bestLapTime;
};

#endif // RACERESULT_H
