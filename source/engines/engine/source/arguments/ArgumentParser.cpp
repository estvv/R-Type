/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** ArgumentsParser
*/

#include "arguments/ArgumentParser.hpp"

namespace engine::arguments
{
    ArgumentParser::ArgumentParser(const std::string &progName, const std::string &description) :
        _help(false), _progName(progName), _description(description)
    {
    }

    auto ArgumentParser::getArgument(int index) -> Argument &
    {
        for (auto &arg : this->_arguments) {
            if (arg.getIndex() == index) {
                return arg;
            }
        }
        throw engine::errors::MissingArgumentError(std::to_string(index));
    }

    auto ArgumentParser::getArgument(const std::string &flag) -> Argument &
    {
        for (auto &arg : this->_arguments) {
            if (arg.getShortFlag() == flag || arg.getLongFlag() == flag) {
                return arg;
            }
        }
        throw engine::errors::UnknownArgument(flag);
    }

    auto ArgumentParser::isArgument(int index) -> bool
    {
        for (auto &arg : this->_arguments) {
            if (arg.getIndex() == index) {
                return true;
            }
        }
        return false;
    }

    auto ArgumentParser::getArgumentValue(const std::string &flag) -> std::any
    {
        for (auto &arg : this->_arguments) {
            if (arg.getShortFlag() == flag || arg.getLongFlag() == flag) {
                return arg.getValue();
            }
        }
        throw engine::errors::UnknownArgument(flag);
    }

    auto ArgumentParser::getHelp(void) const -> bool
    {
        return this->_help;
    }

    auto ArgumentParser::setArgumentValue(const std::string &shortFlag, const std::any &value) -> void
    {
        if (!this->getArgument(shortFlag).isFill()) {
            this->getArgument(shortFlag).setValue(value);
        } else {
            throw engine::errors::DuplicateArgumentError(shortFlag);
        }
    }

    auto ArgumentParser::setArgumentValue(int index, const std::any &value) -> void
    {
        if (!this->getArgument(index).isFill()) {
            this->getArgument(index).setValue(value);
        } else {
            throw engine::errors::DuplicateArgumentError(std::to_string(index));
        }
    }

    auto ArgumentParser::isFlag(const std::string &flag) -> bool
    {
        return flag.size() >= 2 && flag[0] == '-';
    }

    auto ArgumentParser::printHelp(void) -> void
    {
        std::cout << this->_progName << ": " << this->_description << "\n";

        std::cout << "\t[-help/--help]: Help." << "\n";
        for (auto &arg : this->_arguments) {
            std::cout << "\t[" << arg.getShortFlag() << "/" << arg.getLongFlag() << "]: " << arg.getHelp() << "\n";
        }
    }

    auto ArgumentParser::addArgument(const std::string &shortFlag, const std::string &longFlag, const std::string &help, const std::any &defaultValue) -> ArgumentParser &
    {
        this->_arguments.emplace_back(shortFlag, longFlag, help, defaultValue, false);
        return *this;
    }

    auto ArgumentParser::addArgument(int index, const std::string &flag, const std::string &help, const std::any &defaultValue) -> ArgumentParser &
    {
        this->_arguments.emplace_back(index, flag, help, defaultValue, false);
        return *this;
    }

    auto ArgumentParser::parseArguments(int ac, char **av) -> void
    {
        // NOLINTBEGIN(cppcoreguidelines-pro-bounds-pointer-arithmetic)
        for (int i = 1; i < ac; i++) {
            if (ArgumentParser::isFlag(av[i]) && (std::string(av[i]) == "-help" || std::string(av[i]) == "--help")) {
                this->_help = true;
                break;
            }

            if (ArgumentParser::isFlag(av[i])) {
                try {
                    this->getArgument(std::string(av[i]));
                } catch (const engine::errors::UnknownArgument &) {
                    engine::logger::Logger::warn("Unknown argument ignored: " + std::string(av[i]));
                    continue;
                }

                if (i + 1 >= ac) {
                    throw engine::errors::MissingArgumentValueError(av[i]);
                }
                this->setArgumentValue(std::string(av[i]), std::string(av[i + 1]));
                i++;
                continue;
            }
            if (this->isArgument(i)) {
                this->setArgumentValue(i, std::string(av[i]));
            }
        }

        if (this->_help) {
            return;
        }

        for (auto &arg : this->_arguments) {
            if (!arg.isFill()) {
                if (!arg.getValue().has_value()) {
                    throw engine::errors::MissingArgumentError(arg.getShortFlag());
                }
            }
        }
        // NOLINTEND(cppcoreguidelines-pro-bounds-pointer-arithmetic)
    }
}
