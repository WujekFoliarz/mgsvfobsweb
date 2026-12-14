#pragma once

// clang-format off
#include <sqlpp23/core/name/create_name_tag.h>

#include <optional>

#include <sqlpp23/core/basic/table.h>
#include <sqlpp23/core/basic/table_columns.h>
#include <sqlpp23/core/type_traits.h>

namespace TPPWebAPI::Tables {
  struct SteamAvatars_ {
    struct Steamid {
      SQLPP_CREATE_NAME_TAG_FOR_SQL_AND_CPP(steamid, steamid);
      using data_type = ::sqlpp::integral;
      using has_default = std::false_type;
    };
    struct Avatarurl {
      SQLPP_CREATE_NAME_TAG_FOR_SQL_AND_CPP(avatarurl, avatarurl);
      using data_type = ::sqlpp::text;
      using has_default = std::false_type;
    };
    SQLPP_CREATE_NAME_TAG_FOR_SQL_AND_CPP(steam_avatars, steamAvatars);
    template<typename T>
    using _table_columns = sqlpp::table_columns<T,
               Steamid,
               Avatarurl>;
    using _required_insert_columns = sqlpp::detail::type_set<
               sqlpp::column_t<sqlpp::table_t<SteamAvatars_>, Steamid>,
               sqlpp::column_t<sqlpp::table_t<SteamAvatars_>, Avatarurl>>;
  };
  using SteamAvatars = ::sqlpp::table_t<SteamAvatars_>;
} // namespace TPPWebAPI::Tables
