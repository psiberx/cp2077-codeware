#include "WeatherSystemEx.hpp"
#include "Red/RuntimeScene.hpp"

bool App::WeatherSystemEx::SetWeather(Red::CName aWeather, Red::Optional<float> aBlendTime, Red::Optional<uint32_t> aPriority)
{
    auto* system = Raw::WeatherScriptInterface::System::Ref(this);

    if (!system)
        return false;

    if (!Raw::RuntimeSystemWeather::SetWeatherByName(system, aWeather, "", aBlendTime, 0, aPriority))
        return false;

    Raw::RuntimeSystemWeather::CycleWeather::Ref(system) = false;
    return true;
}

bool App::WeatherSystemEx::ResetWeather(Red::Optional<bool> aForceRestore, Red::Optional<float> aBlendTime)
{
    auto* system = Raw::WeatherScriptInterface::System::Ref(this);

    if (!system)
        return false;

    Raw::RuntimeSystemWeather::CycleWeather::Ref(system) = true;

    if (aForceRestore)
    {
        if (!Raw::RuntimeSystemWeather::SetWeatherByIndex(system, 0, "", aBlendTime, 0, 0, true))
            return false;
    }

    return true;
}

Red::Handle<Red::worldEnvironmentDefinition> App::WeatherSystemEx::GetEnvironmentDefinition()
{
    auto* system = Raw::WeatherScriptInterface::System::Ref(this);

    if (!system)
        return {};

    auto* environmentSystem = Raw::RuntimeSystemWeather::EnvironmentSystem::Ref(system);
    return Raw::RuntimeSystemEnvironment::EnvironmentDefinition::Ref(environmentSystem);
}

Red::Handle<Red::worldWeatherState> App::WeatherSystemEx::GetWeatherState()
{
    auto* system = Raw::WeatherScriptInterface::System::Ref(this);

    if (!system)
        return {};

    auto index = Raw::RuntimeSystemWeather::ForceWeather::Ref(system)
        ? Raw::RuntimeSystemWeather::ForcedStateIndex::Ref(system)
        : Raw::RuntimeSystemWeather::CurrentStateIndex::Ref(system);

    Red::Handle<Red::worldWeatherState> state;
    Raw::RuntimeSystemWeather::GetWeatherStateByIndex(system, state, index);

    return state;
}
