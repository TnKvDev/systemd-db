#include "dotenv.h"

#include <iostream>
#include <format>
#include <dpp/dpp.h>

#define MEMBER_ROLE_ID 1571506486243496049

int main() {
    dotenv env(".env");
    std::string token = env.get("BOT_TOKEN", "");
    if (token.empty()) {
        std::cerr << "Failed to retrieve Token\n";
        return 1;
    }
   
    dpp::cluster bot(token, dpp::i_default_intents
                     | dpp::i_message_content | dpp::i_guild_members
    );
    
    bot.on_ready([&bot](const dpp::ready_t& event) {
        std::cout << "Logged in as " << bot.me.username << "\n";
    });

    bot.on_message_create([&bot](const dpp::message_create_t& event) {
        if (event.msg.content == "!ping") {
            bot.message_create(dpp::message(event.msg.channel_id, "pong"));
        }
    });

    bot.on_guild_member_remove([&bot] (const dpp::guild_member_remove_t& event) {
        std::string str = std::format("{} left the server", event.removed.username);

        if (event.removing_guild.system_channel_id) {
            bot.message_create(dpp::message(event.removing_guild.system_channel_id, str));
        }
    });

    bot.on_guild_member_add([&bot](const dpp::guild_member_add_t& event) {
        std::string str = std::format("<@{}> joined the server", event.added.user_id.str());

        if (event.adding_guild.system_channel_id) {
            bot.message_create(dpp::message(event.adding_guild.system_channel_id, str));
        }

        bot.guild_member_add_role(event.adding_guild.id, event.added.user_id, MEMBER_ROLE_ID);
    });
    

    bot.start(dpp::st_wait);
    return 0;
}
