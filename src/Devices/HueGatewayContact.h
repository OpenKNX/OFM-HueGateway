#pragma once

#include "HueGatewayDevice.h"
#include "../HueGatewayClient.h"

/**
 * @brief Hue contact sensor channel (Kontaktsensor).
 *
 * Represents a Hue contact sensor resource (/clip/v2/resource/contact_sensor).
 * The sensor sends its open/closed state (DPST-1-9) via KNX 1-bit
 * status telegram on KO slot 0.
 *
 * Device type discriminator: 3
 */
class HueGatewayContact : public HueGatewayDevice
{
public:
    HueGatewayContact(const String& resourceId, const String& name)
        : _resourceId(resourceId)
        , _name(name)
        , _contactOpen(false)
        , _contactKnown(false)
        , _reachable(false)
        , _reachableKnown(false)
        , _tampered(false)
        , _tamperKnown(false)
        , _batteryPercent(255)
        , _koContactStatus(0)
        , _optTamper(false),    _koTamper(0)
        , _optBattery(false),   _koBattery(0)
        , _optReachable(false), _koReachable(0)
        , _initialized(false)
    {}

    PT_HUEChannelType deviceType() const override { return PT_HUEChannelType::Kontaktsensor; }

    String getResourceId() const override { return _resourceId; }
    String getName() const override { return _name; }
    bool isReachable() const override { return _reachable; }

    /** Returns true when the contact is open. */
    bool isContactOpen() const { return _contactOpen; }

    /**
     * @brief Initializes KO mapping.
     * @param koContactStatus KO number for contact status (KO slot 0, DPST-1-9)
     * @param optTamper    Enable Tamper-KO (slot 3, DPST-1-1)
     * @param optBattery   Enable Battery-KO (slot 4, DPST-5-1)
     * @param optReachable Enable Reachable-KO (slot 9, DPST-1-2)
     */
    void begin(uint16_t koContactStatus,
               bool optTamper    = false, uint16_t koTamper    = 0,
               bool optBattery   = false, uint16_t koBattery   = 0,
               bool optReachable = false, uint16_t koReachable = 0)
    {
        _koContactStatus = koContactStatus;
        _optTamper    = optTamper;    _koTamper    = koTamper;
        _optBattery   = optBattery;   _koBattery   = koBattery;
        _optReachable = optReachable; _koReachable = koReachable;
        _initialized  = true;
    }

    /** Sets the contact service RID (for SSE event matching). */
    void setContactServiceRid(const String& rid) { _contactServiceRid = rid; }

    /** RID to read the contact state with (the configured ID is usually the device RID). */
    String getContactRid() const { return _contactServiceRid.length() > 0 ? _contactServiceRid : _resourceId; }

    String getOwnerRid() const override { return _ownerRid.length() > 0 ? _ownerRid : _resourceId; }

    /** Returns true if the given SSE resource ID matches this sensor. */
    bool matchesServiceRid(const String& rid) const
    {
        if (_contactServiceRid.length() > 0)
            return _contactServiceRid.equalsIgnoreCase(rid);
        return _resourceId.equalsIgnoreCase(rid);
    }

    bool matchesEventRid(const String& rid) const override { return matchesServiceRid(rid); }

    /**
     * @brief Lightweight update from SSE event (contact only, no optional KO data).
     */
    void updateContactOnly(bool contactOpen)
    {
        const bool changed = !_contactKnown || (_contactOpen != contactOpen);
        _contactOpen = contactOpen;
        _contactKnown = true;
        if (changed && _initialized)
            sendStatusToKnx();
    }

    /**
     * @brief Updates state from a bridge read and sends changed values to KNX.
     * Values the bridge did not deliver keep their last state.
     */
    void updateFromState(const HueGatewayContactState& s)
    {
        if (!_initialized) return;
        _ownerRid = s.ownerRid;
        updateContactOnly(s.contactOpen);
        if (s.reachableKnown)
        {
            _reachable = s.reachable;
            _reachableKnown = true;
        }
        if (s.tamperKnown)
        {
            _tampered = s.tampered;
            _tamperKnown = true;
        }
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
            case Type::Tamper:
                _tampered = (update.value != 0.0f);
                _tamperKnown = true;
                break;
            case Type::Battery: _batteryPercent = static_cast<uint8_t>(update.value); break;
            default: return;
        }
        sendOptionalKosToKnx();
    }

    void sendStatusToKnx() override;
    void sendOptionalKosToKnx();

private:
    String _resourceId;
    String _name;
    String _contactServiceRid;  // contact_sensor service RID for SSE matching
    String _ownerRid;           // device RID, for service events
    bool _contactOpen;
    bool _contactKnown;         // false until the first value from the bridge
    bool _reachable;
    bool _reachableKnown;
    bool _tampered;
    bool _tamperKnown;
    uint8_t _batteryPercent;
    uint16_t _koContactStatus;
    bool _optTamper;    uint16_t _koTamper;
    bool _optBattery;   uint16_t _koBattery;
    bool _optReachable; uint16_t _koReachable;
    bool _initialized;
};
