#pragma once

#include <cstdint>
#include <tuple>
#include <span>
#include <functional>

namespace St7789v
{

    struct ITransmissionFrame
    {
        virtual constexpr ~ITransmissionFrame() = default;
        virtual uint8_t GetCommand() const = 0;
        virtual bool HasDelay() const = 0;
        virtual std::span<const uint8_t> GetData() const = 0;
    };

    template <uint8_t Cmd, bool Delay, uint8_t... Bytes>
    struct TransmissionFrameStatic final : public ITransmissionFrame {
        static constexpr std::array<uint8_t, sizeof...(Bytes)> storage = {Bytes...};

        uint8_t GetCommand() const override { return Cmd; }

        bool HasDelay() const override { return Delay; }

        std::span<const uint8_t> GetData() const override {
            return std::span<const uint8_t>(storage.data(), storage.size());
        }
    };

    struct TransmissionFrame : public ITransmissionFrame
    {
        uint8_t command;
        bool delay;
        std::span<const uint8_t> data;

        constexpr TransmissionFrame(uint8_t command, std::span<const uint8_t> data) : command(command), data(data) {}

        uint8_t GetCommand() const override { return command; }

        bool HasDelay() const override { return false; }

        std::span<const uint8_t> GetData() const override { return data; }
    };

    // Store them in an array of reference_wrappers pointing to ITransmissionFrame
    template <class... Ts>
    inline constexpr auto MakeCommandSequence(Ts&&... frames)
    {
        return std::array<std::reference_wrapper<const ITransmissionFrame>, sizeof...(Ts)>{
            std::cref(frames)...
        };
    }


    // Example commands of different lengths
    // inline constexpr TransmissionFrame<0x36, false, 0x55> cmdSet1{}; 
    // inline constexpr TransmissionFrame<0x11, false>        cmdSet2{}; 
    // inline constexpr TransmissionFrame<0x29, false, 0xAA, 0xBB, 0xCC> cmdSet3{};

    // inline constexpr auto commandSequence = MakeCommandSequence(cmdSet1, cmdSet2, cmdSet3);

    class ITransport
    {
    public:
        virtual ~ITransport() = default;
        
        virtual void Write(const ITransmissionFrame& transmissionFrame) = 0;
        virtual void Read(const uint8_t command, std::span<uint8_t> data) = 0;

    };
} // namespace St7789v
