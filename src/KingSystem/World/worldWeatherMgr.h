#pragma once

#include "KingSystem/Utils/Types.h"
#include "KingSystem/World/worldDefines.h"
#include "KingSystem/World/worldJob.h"

namespace ksys::world {

constexpr u32 NumWeatherCycles = 3;

// This may be incorrect
struct ClimateWeathers {
    s32 weather[NumWeatherCycles];
};

// TODO
class WeatherMgr : public Job {
public:
    WeatherMgr();

    JobType getType() const override { return JobType::Weather; }

    void reset();
    void onUnload();
    void rerollClimateWindPowers();

    static bool isExposureZero();
    void loadInfo();
    WeatherType rollNewWeather(Climate climate);
    bool saveClimateWeathersToGameData();
    WeatherType getClimateWeatherSlot5(Climate climate) const;
    WeatherType getClimateWeatherSlot0(Climate climate) const;
    WeatherType getClimateWeatherSlot1(Climate climate) const;
    WeatherType getClimateWeatherSlot2(Climate climate) const;
    WeatherType getClimateWeatherSlot3(Climate climate) const;
    WeatherType getClimateWeatherSlot4(Climate climate) const;
    bool isGetPlayerStole2() const;

    WeatherType getWeather() const;
    WeatherType getWeather2() const { return mWeather2; }

    u8 _20[0x24 - 0x20];
    float _24;

private:
    WeatherType mWeather;   // 0x28
    WeatherType mWeather2;  // 0x32

public:
    WeatherType _2a[NumClimates * NumWeatherCycles * 6];
    u8 _193;
    ClimateWeathers mClimateWeathers[NumClimates];  // 0x194
    u8 _284[0x318 - 0x284];
    float mTimeBlock;  // 0x318
    u32 mWeekDay;      // 0x31c
    u8 _31c[0x393 - 0x320];
    u8 mBlueskyRain;
    u8 _394[0x398 - 0x394];
};
KSYS_CHECK_SIZE_NX150(WeatherMgr, 0x398);

}  // namespace ksys::world
