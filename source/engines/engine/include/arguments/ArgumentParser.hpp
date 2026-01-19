/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** ArgumentsParser
*/

#pragma once

#include <string>
#include <vector>
#include "arguments/Argument.hpp"
#include "errors/Errors.hpp"
#include "logger/Logger.hpp"

namespace engine::arguments
{
    /**
     * @brief Parses command-line arguments
     */
    class ArgumentParser
    {
        public:
            /**
             * @brief Construct a new Argument Parser object
             *
             * @param progName The program name
             * @param description The program description
             */
            ArgumentParser(const std::string &progName, const std::string &description = "");

            /**
             * @brief Destroy the Argument Parser object
             *
             */
            ~ArgumentParser() = default;

            /**
             * @brief Get the Argument object
             *
             * @param index Index of the argument
             * @return The Argument object
             */
            auto getArgument(int index) -> Argument &;

            /**
             * @brief Get the Argument object
             *
             * @param shortFlag Short flag of the argument
             * @return The Argument object
             */
            auto getArgument(const std::string &shortFlag) -> Argument &;

            /**
             * @brief Get the Argument Value object
             *
             * @param shortFlag Short flag of the argument
             * @return The value of the argument
             */
            auto getArgumentValue(const std::string &shortFlag) -> std::any;

            /**
             * @brief Check if the argument exists
             *
             * @param index Index of the argument
             * @return true if exists
             * @return false otherwise
             */
            auto isArgument(int index) -> bool;

            /**
             * @brief Get the Help object
             *
             * @return true if help is requested
             * @return false otherwise
             */
            auto getHelp(void) const -> bool;

            /**
             * @brief Set the Argument Value object
             *
             * @param shortFlag Short flag of the argument
             * @param value Value to set
             */
            auto setArgumentValue(const std::string &shortFlag, const std::any &value) -> void;

            /**
             * @brief Set the Argument Value object
             *
             * @param index Index of the argument
             * @param value Value to set
             */
            auto setArgumentValue(int index, const std::any &value) -> void;

            /**
             * @brief Check if a flag is an argument
             *
             * @param flag Flag to check
             * @return true if the flag is an argument
             * @return false otherwise
             */
            static auto isFlag(const std::string &flag) -> bool;

            /**
             * @brief Print the help message
             */
            auto printHelp(void) -> void;

            /**
             * @brief Parse the command line arguments
             *
             * @param ac Argument count
             * @param argv Argument values
             */
            auto parseArguments(int ac, char **av) -> void;

            /**
             * @brief Add an argument
             *
             * @param shortFlag Short flag of the argument
             * @param longFlag Long flag of the argument
             * @param help Help message of the argument
             * @param defaultValue Default value of the argument
             * @return Reference to the ArgumentParser object
             */
            auto addArgument(const std::string &shortFlag, const std::string &longFlag = "", const std::string &help = "", const std::any &defaultValue = std::any()) -> ArgumentParser &;

            /**
             * @brief Add a positional argument
             *
             * @param index Index of the argument
             * @param flag Flag of the argument
             * @param help Help message of the argument
             * @param defaultValue Default value of the argument
             * @return Reference to the ArgumentParser object
             */
            auto addArgument(int index, const std::string &flag, const std::string &help = "", const std::any &defaultValue = std::any()) -> ArgumentParser &;

        private:
            /**
             * @brief Help requested
             */
            bool _help;

            /**
             * @brief The program name
             */
            std::string _progName;

            /**
             * @brief The program description
             */
            std::string _description;

            /**
             * @brief The list of arguments
             */
            std::vector<Argument> _arguments;
    };
}
