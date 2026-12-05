#include <boost/ut.hpp>
#include <limits>
#include <pqrs/hid/extra/nlohmann_json.hpp>

namespace {
using namespace boost::ut;
using namespace boost::ut::literals;

template <typename t>
void number_value_exception_test() {
  try {
    nlohmann::json().get<t>();
    expect(false);
  } catch (pqrs::json::unmarshal_error& ex) {
    expect(std::string_view("json must be number, but is `null`") == ex.what());
  } catch (...) {
    expect(false);
  }

  try {
    nlohmann::json(true).get<t>();
    expect(false);
  } catch (pqrs::json::unmarshal_error& ex) {
    expect(std::string_view("json must be number, but is `true`") == ex.what());
  } catch (...) {
    expect(false);
  }

  try {
    nlohmann::json::object().get<t>();
    expect(false);
  } catch (pqrs::json::unmarshal_error& ex) {
    expect(std::string_view("json must be number, but is `{}`") == ex.what());
  } catch (...) {
    expect(false);
  }

  try {
    nlohmann::json::array().get<t>();
    expect(false);
  } catch (pqrs::json::unmarshal_error& ex) {
    expect(std::string_view("json must be number, but is `[]`") == ex.what());
  } catch (...) {
    expect(false);
  }

  try {
    nlohmann::json("1234").get<t>();
    expect(false);
  } catch (pqrs::json::unmarshal_error& ex) {
    expect(std::string_view("json must be number, but is `\"1234\"`") == ex.what());
  } catch (...) {
    expect(false);
  }
}

template <typename t>
void string_value_exception_test() {
  try {
    nlohmann::json().get<t>();
    expect(false);
  } catch (pqrs::json::unmarshal_error& ex) {
    expect(std::string_view("json must be string, but is `null`") == ex.what());
  } catch (...) {
    expect(false);
  }

  try {
    nlohmann::json(true).get<t>();
    expect(false);
  } catch (pqrs::json::unmarshal_error& ex) {
    expect(std::string_view("json must be string, but is `true`") == ex.what());
  } catch (...) {
    expect(false);
  }

  try {
    nlohmann::json::object().get<t>();
    expect(false);
  } catch (pqrs::json::unmarshal_error& ex) {
    expect(std::string_view("json must be string, but is `{}`") == ex.what());
  } catch (...) {
    expect(false);
  }

  try {
    nlohmann::json::array().get<t>();
    expect(false);
  } catch (pqrs::json::unmarshal_error& ex) {
    expect(std::string_view("json must be string, but is `[]`") == ex.what());
  } catch (...) {
    expect(false);
  }

  try {
    nlohmann::json(1234).get<t>();
    expect(false);
  } catch (pqrs::json::unmarshal_error& ex) {
    expect(std::string_view("json must be string, but is `1234`") == ex.what());
  } catch (...) {
    expect(false);
  }
}
} // namespace

void run_nlohmann_json_test() {
  using namespace boost::ut;
  using namespace boost::ut::literals;

  "HID identifiers check their underlying integer ranges"_test = [] {
    using namespace pqrs::hid;
    static constexpr auto signed_max = std::numeric_limits<int32_t>::max();
    static constexpr auto signed_min = std::numeric_limits<int32_t>::min();
    static constexpr auto unsigned_max = std::numeric_limits<uint64_t>::max();

    auto check_signed = []<class T> {
      expect(nlohmann::json(signed_max).get<T>() == T(signed_max));
      expect(nlohmann::json(signed_min).get<T>() == T(signed_min));
      expect(nlohmann::json(-12.75).get<T>() == T(-12));
      expect(throws<pqrs::json::unmarshal_error>([] {
        nlohmann::json(int64_t{signed_max} + 1).get<T>();
      }));
      expect(throws<pqrs::json::unmarshal_error>([] {
        nlohmann::json(int64_t{signed_min} - 1).get<T>();
      }));
    };
    check_signed.operator()<report_id::value_t>();
    check_signed.operator()<usage::value_t>();
    check_signed.operator()<usage_page::value_t>();

    auto check_unsigned = []<class T> {
      expect(nlohmann::json(unsigned_max).get<T>() == T(unsigned_max));
      expect(throws<pqrs::json::unmarshal_error>([] {
        nlohmann::json(-1).get<T>();
      }));
      expect(throws<pqrs::json::unmarshal_error>([] {
        nlohmann::json(0x1p64).get<T>();
      }));
    };
    check_unsigned.operator()<country_code::value_t>();
    check_unsigned.operator()<product_id::value_t>();
    check_unsigned.operator()<vendor_id::value_t>();
  };

  "nlohmann_json"_test = [] {
    uint64_t u64 = 13835058055282163712ull; // 2^63 + 2^62
    int32_t i32 = 1610612736;               // 2^30 + 2^29

    //
    // number values
    //

    // country_code

    {
      using t = pqrs::hid::country_code::value_t;

      {
        t value1(u64);
        nlohmann::json json = value1;
        auto value2 = json.get<t>();
        expect(value1 == value2);
        expect(json.dump() == "13835058055282163712");
      }

      number_value_exception_test<t>();
    }

    // product_id

    {
      using t = pqrs::hid::product_id::value_t;

      {
        t value1(u64);
        nlohmann::json json = value1;
        auto value2 = json.get<t>();
        expect(value1 == value2);
        expect(json.dump() == "13835058055282163712");
      }

      number_value_exception_test<t>();
    }

    // report_id

    {
      using t = pqrs::hid::report_id::value_t;

      {
        t value1(i32);
        nlohmann::json json = value1;
        auto value2 = json.get<t>();
        expect(value1 == value2);
        expect(json.dump() == "1610612736");
      }

      number_value_exception_test<t>();
    }

    // usage_page

    {
      using t = pqrs::hid::usage_page::value_t;

      {
        t value1(i32);
        nlohmann::json json = value1;
        auto value2 = json.get<t>();
        expect(value1 == value2);
        expect(json.dump() == "1610612736");
      }

      number_value_exception_test<t>();
    }

    // usage

    {
      using t = pqrs::hid::usage::value_t;

      {
        t value1(i32);
        nlohmann::json json = value1;
        auto value2 = json.get<t>();
        expect(value1 == value2);
        expect(json.dump() == "1610612736");
      }

      number_value_exception_test<t>();
    }

    // vendor_id

    {
      using t = pqrs::hid::vendor_id::value_t;

      {
        t value1(u64);
        nlohmann::json json = value1;
        auto value2 = json.get<t>();
        expect(value1 == value2);
        expect(json.dump() == "13835058055282163712");
      }

      number_value_exception_test<t>();
    }

    //
    // string values
    //

    {
      using t = pqrs::hid::manufacturer_string::value_t;

      {
        t value1("m1");
        nlohmann::json json = value1;
        auto value2 = json.get<t>();
        expect(value1 == value2);
        expect(json.dump() == "\"m1\"");
      }

      string_value_exception_test<t>();
    }

    {
      using t = pqrs::hid::product_string::value_t;

      {
        t value1("p1");
        nlohmann::json json = value1;
        auto value2 = json.get<t>();
        expect(value1 == value2);
        expect(json.dump() == "\"p1\"");
      }

      string_value_exception_test<t>();
    }

    //
    // usage_pair
    //

    {
      using t = pqrs::hid::usage_pair;

      try {
        nlohmann::json().get<t>();
        expect(false);
      } catch (pqrs::json::unmarshal_error& ex) {
        expect(std::string_view("json must be object, but is `null`") == ex.what());
      } catch (...) {
        expect(false);
      }

      try {
        nlohmann::json::array().get<t>();
        expect(false);
      } catch (pqrs::json::unmarshal_error& ex) {
        expect(std::string_view("json must be object, but is `[]`") == ex.what());
      } catch (...) {
        expect(false);
      }

      auto json = nlohmann::json::object({
          {"usage_page", 1234},
          {"usage", 5678},
      });
      pqrs::hid::usage_pair usage_pair = json;
      expect(usage_pair.get_usage_page() == pqrs::hid::usage_page::value_t(1234));
      expect(usage_pair.get_usage() == pqrs::hid::usage::value_t(5678));

      expect(json.dump() == "{\"usage\":5678,\"usage_page\":1234}");

      nlohmann::json serialized = usage_pair;
      expect(serialized.dump() == "{\"usage\":5678,\"usage_page\":1234}");

      try {
        nlohmann::json::object({
                                   {"unknown", 0},
                               })
            .get<t>();
        expect(false);
      } catch (pqrs::json::unmarshal_error& ex) {
        expect(std::string_view("unknown key: `unknown`") == ex.what());
      } catch (...) {
        expect(false);
      }
    }
  };
}
