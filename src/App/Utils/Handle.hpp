#pragma once

namespace App
{
inline Red::Handle<Red::IScriptable> ToScriptable(const Red::Handle<Red::ISerializable>& aValue)
{
    return Red::Cast<Red::IScriptable>(aValue);
}

inline Red::Handle<Red::ISerializable> ToSerializable(const Red::Handle<Red::IScriptable>& aValue)
{
    return Red::Cast<Red::ISerializable>(aValue);
}
}

RTTI_DEFINE_GLOBALS({
    RTTI_FUNCTION(App::ToScriptable);
    RTTI_FUNCTION(App::ToSerializable);
});
