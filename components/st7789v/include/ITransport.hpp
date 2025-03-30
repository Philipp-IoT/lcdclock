/**
 * @file 
 * @date 2025-03-02
 * @author Philipp Bolte (philipp@bolte.engineer)
 * 
 * @brief Transport layer interface for the ST7789V display driver
 */
#pragma once

#include <cstdint>
#include <functional>
#include <span>
#include <tuple>

namespace St7789v
{

    /**
     * @brief Interface for a constant transmission frame
     *        This is used for transmitting data to the display
     */
    struct ITransmissionFrameConst
    {
        virtual constexpr ~ITransmissionFrameConst() = default;

        /**
         * @brief Get the command to issue
         *
         * @return uint8_t The command to issue
         */
        virtual uint8_t GetCommand() const = 0;

        /**
         * @brief Determines if a delay is required after issueing the command sequence
         *
         * @return True, if a static delay should be inserted after the command sequence, false otherwise
         */
        virtual bool HasDelay() const = 0;

        /**
         * @brief Get the constant data
         *        For transmit, this is the data to send
         *        For a receive frame, this can also be the received data
         *
         * @return std::span<const uint8_t> The data
         */
        virtual std::span<const uint8_t> GetData() const = 0;
    };

    /**
     * @brief Constant transmission frame
     */
    class TransmissionFrameConst : public ITransmissionFrameConst
    {
    public:
        constexpr TransmissionFrameConst(uint8_t command, std::span<const uint8_t> data)
            : command(command), data(data) {}

        /// @copydoc ITransmissionFrameConst::GetCommand()
        uint8_t GetCommand() const override { return command; }

        /// @copydoc ITransmissionFrameConst::HasDelay()
        bool HasDelay() const override { return false; }

        /// @copydoc ITransmissionFrameConst::GetData()
        std::span<const uint8_t> GetData() const override { return data; }

    private:
        const uint8_t command;
        bool delay;
        std::span<const uint8_t> data;
    };

    /**
     * @brief Static transmission frame that is defined at compile time (in ROM)
     * @tparam Cmd The command to issue
     * @tparam Delay True, if a delay should be inserted after the command sequence, false otherwise
     * @tparam Bytes The data to send
     */
    template <uint8_t Cmd, bool Delay, uint8_t... Bytes>
    class TransmissionFrameStatic final : public ITransmissionFrameConst
    {
    public:
        /// @copydoc ITransmissionFrameConst::GetCommand()
        uint8_t GetCommand() const override { return Cmd; }

        /// @copydoc ITransmissionFrameConst::HasDelay()
        bool HasDelay() const override { return Delay; }

        /// @copydoc ITransmissionFrameConst::GetData()
        std::span<const uint8_t> GetData() const override
        {
            return std::span<const uint8_t>(storage.data(), storage.size());
        }

    private:
        static constexpr std::array<uint8_t, sizeof...(Bytes)> storage = {Bytes...};
    };

    /**
     * @brief Interface for a transmission frame
     *        This can be used to read data from the display
     *
     *        This is a mutable version of ITransmissionFrameConst.
     *        It is used for reading data from the display.
     */
    struct ITransmissionFrame : public ITransmissionFrameConst
    {
        // Inherit GetData() from ITransmissionFrameConst
        using ITransmissionFrameConst::GetData;

        /**
         * @brief Get the data buffer
         *
         * @return std::span<uint8_t> The data buffer
         */
        virtual std::span<uint8_t> GetData() = 0;
    };

    /**
     * @brief Non-constant transmission frame
     */
    class TransmissionFrame : public ITransmissionFrame
    {
    public:
        TransmissionFrame(uint8_t command, std::span<uint8_t> data)
            : command(command), data(data) {}

        /// @copydoc ITransmissionFrameConst::GetCommand()
        uint8_t GetCommand() const override { return command; }

        /// @copydoc ITransmissionFrameConst::HasDelay()
        bool HasDelay() const override { return delay; }

        /// @copydoc ITransmissionFrameConst::GetData()
        std::span<const uint8_t> GetData() const override { return data; }

        /// @copydoc ITransmissionFrame::GetData()
        std::span<uint8_t> GetData() override { return data; }

    private:
        const uint8_t command;
        bool delay;
        std::span<uint8_t> data;
    };

    /// @brief Generate a constexpr sequence of command frames
    /// @tparam ...Ts Type of the transmission frame. Is deduced from the arguments.
    /// @param ...frames Initializer list of transmission frames
    /// @return  A constexpr array of reference wrappers to the transmission frames
    template <class... Ts>
    inline constexpr auto MakeCommandSequence(Ts&&... frames)
    {
        return std::array<std::reference_wrapper<const ITransmissionFrameConst>, sizeof...(Ts)>{
            std::cref(frames)...};
    }

    /**
     * @brief Alias for a span of constant transmission frame references
     */
    using CommandSequenceSpan = std::span<const std::reference_wrapper<const ITransmissionFrameConst>>;

    /**
     * @brief Interface for a transport
     *        This is used to send and receive data to/from the display
     */
    class ITransport
    {
    public:
        virtual ~ITransport() = default;

        /**
         * @brief Write data to the display
         * @param transmissionFrame A constant reference to the frame to write
         */
        virtual void Write(const ITransmissionFrameConst& transmissionFrame) = 0;

        /**
         * @brief Read data from the display
         * @param transmissionFrame A reference to a mutable frame to read into
         */
        virtual void Read(ITransmissionFrame& transmissionFrame) = 0;
    };
}  // namespace St7789v
