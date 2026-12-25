#include "cli/CommandHandler.hpp"

#include <cstddef>
#include <utility>
#include <vector>

#include "cli/CommandParser.hpp"
#include "core/Constants.hpp"
#include "core/Types.hpp"
#include "exceptions/Exceptions.hpp"
#include "strategies/RpsStrategy.hpp"

CommandHandler::CommandHandler(UTournamentSystem &system)
    : system_(system)
{
    register_commands();
}

void CommandHandler::register_commands()
{
    handlers_[{Constants::METHOD_POST, Constants::CMD_LOGIN}] =
        &CommandHandler::handle_login;
    handlers_[{Constants::METHOD_POST, Constants::CMD_LOGOUT}] =
        &CommandHandler::handle_logout;
    handlers_[{Constants::METHOD_POST, Constants::CMD_CREATE_TOURNAMENT}] =
        &CommandHandler::handle_create_tournament;
    handlers_[{Constants::METHOD_POST, Constants::CMD_START_TOURNAMENT}] =
        &CommandHandler::handle_start_tournament;
    handlers_[{Constants::METHOD_POST, Constants::CMD_CREATE_TEAM}] =
        &CommandHandler::handle_create_team;
    handlers_[{Constants::METHOD_POST, Constants::CMD_INVITE}] =
        &CommandHandler::handle_invite;
    handlers_[{Constants::METHOD_POST, Constants::CMD_ACCEPT_INVITATION}] =
        &CommandHandler::handle_accept_invitation;
    handlers_[{Constants::METHOD_POST, Constants::CMD_REJECT_INVITATION}] =
        &CommandHandler::handle_reject_invitation;
    handlers_[{Constants::METHOD_POST, Constants::CMD_REGISTER}] =
        &CommandHandler::handle_register;
    handlers_[{Constants::METHOD_POST, Constants::CMD_LINEUP}] =
        &CommandHandler::handle_lineup;
    handlers_[{Constants::METHOD_POST, Constants::CMD_SET_STRATEGY}] =
        &CommandHandler::handle_set_strategy;
    handlers_[{Constants::METHOD_POST, Constants::CMD_START_MATCH}] =
        &CommandHandler::handle_start_match;

    handlers_[{Constants::METHOD_GET, Constants::CMD_TOURNAMENTS}] =
        &CommandHandler::handle_get_tournaments;
    handlers_[{Constants::METHOD_GET, Constants::CMD_CUPS}] =
        &CommandHandler::handle_get_cups;
    handlers_[{Constants::METHOD_GET, Constants::CMD_PARTICIPANTS}] =
        &CommandHandler::handle_get_participants;
    handlers_[{Constants::METHOD_GET, Constants::CMD_TEAMS}] =
        &CommandHandler::handle_get_teams;
    handlers_[{Constants::METHOD_GET, Constants::CMD_INVITATIONS}] =
        &CommandHandler::handle_get_invitations;
    handlers_[{Constants::METHOD_GET, Constants::CMD_MATCHES}] =
        &CommandHandler::handle_get_matches;
    handlers_[{Constants::METHOD_GET, Constants::CMD_RESULT}] =
        &CommandHandler::handle_get_result;
}

std::optional<std::string> CommandHandler::execute_line(const std::string &line)
{
    try
    {
        auto header = CommandParser::parse_header(line);
        if (!header.has_value())
        {
            return std::nullopt;
        }

        CommandKey key{header->method, header->command};
        auto it = handlers_.find(key);
        if (it == handlers_.end())
        {
            throw NotFoundException();
        }

        CommandRequest request = CommandParser::build_request(*header);
        return (this->*(it->second))(request);
    }
    catch (const AppException &ex)
    {
        return ex.what();
    }
}

std::pair<std::string, std::string> CommandHandler::parse_starters(const std::string &raw)
{
    std::size_t comma_pos = raw.find(Constants::CSV_DELIMITER);
    if (comma_pos == std::string::npos)
    {
        throw BadRequestException();
    }
    if (raw.find(Constants::CSV_DELIMITER, comma_pos + 1) != std::string::npos)
    {
        throw BadRequestException();
    }

    std::string starter1 = raw.substr(0, comma_pos);
    std::string starter2 = raw.substr(comma_pos + 1);
    if (starter1.empty() || starter2.empty())
    {
        throw BadRequestException();
    }

    return {std::move(starter1), std::move(starter2)};
}

std::string CommandHandler::join_lines(const std::vector<std::string> &lines)
{
    if (lines.empty())
    {
        return Constants::RESP_EMPTY;
    }

    std::string result;
    for (std::size_t i = 0; i < lines.size(); ++i)
    {
        if (i > 0)
        {
            result.push_back('\n');
        }
        result += lines[i];
    }
    return result;
}

std::string CommandHandler::handle_login(const CommandRequest &request)
{
    const std::string &username = request.require_arg(Constants::ARG_USERNAME);
    const std::string &password = request.require_arg(Constants::ARG_PASSWORD);
    system_.login(username, password);
    return Constants::RESP_OK;
}

std::string CommandHandler::handle_logout(const CommandRequest &request)
{
    (void)request;
    system_.logout();
    return Constants::RESP_OK;
}

std::string CommandHandler::handle_create_tournament(const CommandRequest &request)
{
    const std::string &name = request.require_arg(Constants::ARG_NAME);
    bool has_football = request.require_binary_flag(Constants::ARG_FOOTBALL);
    bool has_rps = request.require_binary_flag(Constants::ARG_RPS);
    system_.create_tournament(name, has_football, has_rps);
    return Constants::RESP_OK;
}

std::string CommandHandler::handle_start_tournament(const CommandRequest &request)
{
    int tournament_id = request.require_positive_int(Constants::ARG_TOURNAMENT);
    system_.start_tournament(tournament_id);
    return Constants::RESP_OK;
}

std::string CommandHandler::handle_create_team(const CommandRequest &request)
{
    int tournament_id = request.require_positive_int(Constants::ARG_TOURNAMENT);
    const std::string &name = request.require_arg(Constants::ARG_NAME);
    system_.create_team(tournament_id, name);
    return Constants::RESP_OK;
}

std::string CommandHandler::handle_invite(const CommandRequest &request)
{
    int team_id = request.require_positive_int(Constants::ARG_TEAM);
    const std::string &username = request.require_arg(Constants::ARG_USER);
    system_.invite(team_id, username);
    return Constants::RESP_OK;
}

std::string CommandHandler::handle_accept_invitation(const CommandRequest &request)
{
    int invitation_id = request.require_positive_int(Constants::ARG_INVITATION);
    system_.accept_invitation(invitation_id);
    return Constants::RESP_OK;
}

std::string CommandHandler::handle_reject_invitation(const CommandRequest &request)
{
    int invitation_id = request.require_positive_int(Constants::ARG_INVITATION);
    system_.reject_invitation(invitation_id);
    return Constants::RESP_OK;
}

std::string CommandHandler::handle_register(const CommandRequest &request)
{
    int cup_id = request.require_positive_int(Constants::ARG_CUP);
    std::optional<int> team_id = request.get_optional_positive_int(Constants::ARG_TEAM);
    system_.register_in_cup(cup_id, team_id);
    return Constants::RESP_OK;
}

std::string CommandHandler::handle_lineup(const CommandRequest &request)
{
    int match_id = request.require_positive_int(Constants::ARG_MATCH);
    const std::string &starters_raw = request.require_arg(Constants::ARG_STARTERS);
    const std::string &substitute = request.require_arg(Constants::ARG_SUBSTITUTE);

    auto [starter1, starter2] = parse_starters(starters_raw);
    system_.set_lineup(match_id, starter1, starter2, substitute);
    return Constants::RESP_OK;
}

std::string CommandHandler::handle_set_strategy(const CommandRequest &request)
{
    int tournament_id = request.require_positive_int(Constants::ARG_TOURNAMENT);
    const std::string &strategy_raw = request.require_arg(Constants::ARG_STRATEGY);

    std::optional<RpsStrategyType> strategy_type =
        RpsStrategyFactory::parse_type(strategy_raw);
    if (!strategy_type.has_value())
    {
        throw BadRequestException();
    }

    RpsStrategyConfig config;
    config.type = *strategy_type;

    if (config.type == RpsStrategyType::CUSTOM)
    {
        const std::string &moves = request.require_arg(Constants::ARG_MOVES);
        if (!RpsStrategyFactory::is_valid_custom_moves(moves))
        {
            throw BadRequestException();
        }
        config.custom_moves = moves;
    }

    system_.set_strategy(tournament_id, std::move(config));
    return Constants::RESP_OK;
}

std::string CommandHandler::handle_start_match(const CommandRequest &request)
{
    int match_id = request.require_positive_int(Constants::ARG_MATCH);
    system_.start_match(match_id);
    return Constants::RESP_OK;
}

std::string CommandHandler::handle_get_tournaments(const CommandRequest &request)
{
    bool mine_only = false;
    if (auto mine = request.get_optional_arg(Constants::ARG_MINE); mine.has_value())
    {
        if (*mine != Constants::FLAG_YES)
        {
            throw BadRequestException();
        }
        mine_only = true;
    }

    std::vector<const Tournament *> tournaments = system_.get_tournaments(mine_only);
    std::vector<std::string> lines;
    lines.reserve(tournaments.size());

    for (const Tournament *tournament : tournaments)
    {
        lines.push_back(
            std::to_string(tournament->get_id()) + " " +
            tournament->get_name() + " " +
            to_string(tournament->get_state()) + " " +
            tournament->format_cups());
    }

    return join_lines(lines);
}

std::string CommandHandler::handle_get_cups(const CommandRequest &request)
{
    int tournament_id = request.require_positive_int(Constants::ARG_TOURNAMENT);
    std::vector<const Cup *> cups = system_.get_cups(tournament_id);

    std::vector<std::string> lines;
    lines.reserve(cups.size());

    for (const Cup *cup : cups)
    {
        lines.push_back(
            std::to_string(cup->get_id()) + " " +
            to_string(cup->get_game_type()) + " " +
            to_string(cup->get_state()) + " " +
            std::to_string(cup->get_participant_count()) + " " +
            cup->get_champion_display());
    }

    return join_lines(lines);
}

std::string CommandHandler::handle_get_participants(const CommandRequest &request)
{
    int cup_id = request.require_positive_int(Constants::ARG_CUP);
    std::vector<ParticipantInfo> participants = system_.get_participants(cup_id);

    std::vector<std::string> lines;
    lines.reserve(participants.size());

    for (const ParticipantInfo &info : participants)
    {
        lines.push_back(std::to_string(info.entry_number) + " " + info.name);
    }

    return join_lines(lines);
}

std::string CommandHandler::handle_get_teams(const CommandRequest &request)
{
    int tournament_id = request.require_positive_int(Constants::ARG_TOURNAMENT);
    std::vector<const Team *> teams = system_.get_teams(tournament_id);

    std::vector<std::string> lines;
    lines.reserve(teams.size());

    for (const Team *team : teams)
    {
        lines.push_back(
            std::to_string(team->get_id()) + " " +
            team->get_name() + " " +
            team->get_captain() + " " +
            team->format_members() + " " +
            (team->is_registered() ? Constants::FLAG_YES : Constants::FLAG_NO));
    }

    return join_lines(lines);
}

std::string CommandHandler::handle_get_invitations(const CommandRequest &request)
{
    int tournament_id = request.require_positive_int(Constants::ARG_TOURNAMENT);
    std::vector<InvitationInfo> invitations = system_.get_invitations(tournament_id);

    std::vector<std::string> lines;
    lines.reserve(invitations.size());

    for (const InvitationInfo &info : invitations)
    {
        lines.push_back(
            std::to_string(info.invitation_id) + " " +
            std::to_string(info.team_id) + " " +
            info.team_name + " " +
            info.captain + " " +
            to_string(info.state));
    }

    return join_lines(lines);
}

std::string CommandHandler::handle_get_matches(const CommandRequest &request)
{
    int cup_id = request.require_positive_int(Constants::ARG_CUP);
    std::vector<const Match *> matches = system_.get_matches(cup_id);

    std::vector<std::string> lines;
    lines.reserve(matches.size());

    for (const Match *match : matches)
    {
        lines.push_back(
            std::to_string(match->get_id()) + " " +
            std::to_string(match->get_level()) + " " +
            std::to_string(match->get_bracket_pos()) + " " +
            match->get_left_display() + " " +
            match->get_right_display() + " " +
            to_string(match->get_state()));
    }

    return join_lines(lines);
}

std::string CommandHandler::handle_get_result(const CommandRequest &request)
{
    int match_id = request.require_positive_int(Constants::ARG_MATCH);
    const Match *match = system_.get_match_result(match_id);

    if (match == nullptr)
    {
        return Constants::RESP_EMPTY;
    }

    return std::to_string(match->get_id()) + " " +
           std::to_string(match->get_left_score()) + " " +
           std::to_string(match->get_right_score()) + " " +
           match->get_winner_display() + " " +
           to_string(*match->get_decision());
}