#pragma once

#include "HueGatewayDevice.h"
#include "../HueGatewayClient.h"

/**
 * @brief Hue motion sensor channel (Bewegungsmelder).
 *
 * Represents a Hue motion sensor resource (/clip/v2/resource/motion).
 * The sensor sends its motion state (DPST-1-8) via KNX status
 * telegram on KO slot 0 of the channel block.
 *
 * Device type discriminator: 1
 */
class HueGatewaySensor : public HueGatewayDevice
{
public:
    HueGatewaySensor(const String& resourceId, const String& name)
        : _resourceId(resourceId)
        , _name(name)
        , _motion(false)
        , _motionKnown(false)
        , _reachable(false)
        , _reachableKnown(false)
        , _temperature(NAN)
        , _lightLevelLux(NAN)
        , _batteryPercent(255)
        , _koMotionStatus(0)
        , _optReachable(false), _koReachable(0)
        , _optTemp(false),      _koTemp(0)
        , _optLux(false),       _koLux(0)
        , _optBattery(false),   _koBattery(0)
        , _initialized(false)
    {}

    PT_HUEChannelType deviceType() const override { return PT_HUEChannelType::Bewegungsmelder; }

    String getResourceId() const override { return _resourceId; }
    String getName() const override { return _name; }
    bool isReachable() const override { return _reachable; }
    bool isMotion() const { return _motion; }

    /**
     * @brief Initializes KO mapping.
     * @param koMotionStatus KO number for motion status (KO slot 0, DPST-1-8)
     */
    void begin(uint16_t koMotionStatus,
               bool optReachable = false, uint16_t koReachable = 0,
               bool optTemp = false,      uint16_t koTemp = 0,
               bool optLux = false,       uint16_t koLux = 0,
               bool optBattery = false,   uint16_t koBattery = 0)
    {
        _koMotionStatus = koMotionStatus;
        _optReachable   = optReachable;  _koReachable = koReachable;
        _optTemp        = optTemp;       _koTemp      = koTemp;
        _optLux         = optLux;        _koLux       = koLux;
        _optBattery     = optBattery;    _koBattery   = koBattery;
        _initialized    = true;
    }

    /** Sets the motion service RID (for SSE event matching). */
    void setMotionServiceRid(const String& rid) { _motionServiceRid = rid; }

    /** RID to read the motion state with (the configured ID is usually the device RID). */
    String getMotionRid() const { return _motionServiceRid.length() > 0 ? _motionServiceRid : _resourceId; }

    String getOwnerRid() const override { return _ownerRid.length() > 0 ? _ownerRid : _resourceId; }

    /** Returns true if the given SSE resource ID matches this sensor. */
    bool matchesServiceRid(const String& rid) const
    {
        if (_motionServiceRid.length() > 0)
            return _motionServiceRid.equalsIgnoreCase(rid);
        return _resourceId.equalsIgnoreCase(rid);
    }

    bool matchesEventRid(const String& rid) const override { return matchesServiceRid(rid); }

    /**
     * @brief Lightweight update from SSE event (motion only, no optional KO data).
     */
    void updateMotionOnly(bool motion)
    {
        const bool changed = !_motionKnown || (_motion != motion);
        _motion = motion;
        _motionKnown = true;
        if (changed && _initialized)
            sendStatusToKnx();
    }

    /**
     * @brief Updates state from a bridge read and sends changed values to KNX.
     * Values the bridge did not deliver keep their last state.
     */
    void updateFromState(const HueGatewayMotionState& s)
    {
        if (!_initialized) return;
        _ownerRid = s.ownerRid;
        updateMotionOnly(s.motionDetected);
        if (s.reachableKnown)
        {
            _reachable = s.reachable;
            _reachableKnown = true;
        }
        setTemperature(s.temperature);
        setLightLevel(s.lightLevelLux);
        if (s.batteryPercent != 255)
            _batteryPercent = s.batteryPercent;
        sendOptionalKosToKnx();
    }

    void applyServiceUpdate(const HueGatewayEventSensorUpdate& update) override
    {
        using Type = HueGatewayEventSensorUpdate::Type;
        switch (update.type)
        {
            case Type::Reachable:
                _reachable = (update.value != 0.0f);
                _reachableKnown = true;
                break;
            case Type::Temperature: setTemperature(update.value); break;
            case Type::LightLevel:  setLightLevel(update.value); break;
            case Type::Battery:     _batteryPercent = static_cast<uint8_t>(update.value); break;
            default: return;
        }
        sendOptionalKosToKnx();
    }

    void sendStatusToKnx() override;
    void sendOptionalKosToKnx();

private:
    // Small changes are dropped against the last value kept, not the last one received,
    // so a slow drift still gets through.
    void setTemperature(float celsius)
    {
        if (!isnan(celsius) && (isnan(_temperature) || fabsf(_temperature - celsius) > 0.1f))
            _temperature = celsius;
    }
    void setLightLevel(float lux)
    {
        if (!isnan(lux) && (isnan(_lightLevelLux) || fabsf(_lightLevelLux - lux) > 0.5f))
            _lightLevelLux = lux;
    }

    String _resourceId;
    String _name;
    String _motionServiceRid;   // motion service RID for SSE matching
    String _ownerRid;           // device RID, for service events
    bool _motion;
    bool _motionKnown;          // false until the first value from the bridge
    bool _reachable;
    bool _reachableKnown;
    float _temperature;
    float _lightLevelLux;
    uint8_t _batteryPercent;
    uint16_t _koMotionStatus;
    bool _optReachable; uint16_t _koReachable;
    bool _optTemp;      uint16_t _koTemp;
    bool _optLux;       uint16_t _koLux;
    bool _optBattery;   uint16_t _koBattery;
    bool _initialized;
};
