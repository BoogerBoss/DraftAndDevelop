#include "footballcall/words.h"

#include <cmath>
#include <cstdlib>
#include <cstring>

namespace fcall {

namespace {
const char* const kOnes[] = {"zero", "one", "two", "three", "four", "five", "six", "seven", "eight", "nine", "ten",
                             "eleven", "twelve", "thirteen", "fourteen", "fifteen", "sixteen", "seventeen", "eighteen", "nineteen"};
const char* const kTens[] = {"", "", "twenty", "thirty", "forty", "fifty", "sixty", "seventy", "eighty", "ninety"};

constexpr double kHalfWidth = 160.0 / 6.0; // 26.67 yd, the middle to a sideline
constexpr double kHash = 3.08;            // pro hashes: 18 ft 6 in apart
constexpr double kNumbers = 7.0;          // the numbers' bottoms, from the sideline
} // namespace

std::string number_words(int n)
{
    if (n < 0) return "minus " + number_words(-n);
    if (n < 20) return kOnes[n];
    if (n < 100) return std::string(kTens[n / 10]) + (n % 10 ? std::string("-") + kOnes[n % 10] : std::string());
    if (n < 1000) return std::string(kOnes[n / 100]) + " hundred" + (n % 100 ? " and " + number_words(n % 100) : std::string());
    return std::to_string(n);
}

// Every number in words, matching number_words ("forty", "eighty-seven", "two hundred and fifty"): "fortieth",
// "eighty-seventh", "two hundred and fiftieth". From 100 to 199 without the "one", as a crew says it: "his hundredth",
// "the hundred and twelfth". Past 999, digits with their suffix (review 2026-12-09, A3: 40 was "40th").
std::string ordinal_words(int n)
{
    static const char* const k[] = {"",        "first",      "second",     "third",       "fourth",     "fifth",     "sixth",
                                    "seventh", "eighth",     "ninth",      "tenth",       "eleventh",   "twelfth",   "thirteenth",
                                    "fourteenth", "fifteenth", "sixteenth", "seventeenth", "eighteenth", "nineteenth"};
    static const char* const tens[] = {"", "", "twentieth", "thirtieth", "fortieth", "fiftieth", "sixtieth", "seventieth", "eightieth", "ninetieth"};
    if (n >= 1 && n < 20) return k[n];
    if (n >= 20 && n < 100) return n % 10 == 0 ? std::string(tens[n / 10]) : std::string(kTens[n / 10]) + "-" + k[n % 10];
    if (n >= 100 && n < 1000) {
        const std::string h = n < 200 ? std::string("hundred") : number_words(n / 100) + " hundred";
        return n % 100 == 0 ? h + "th" : h + " and " + ordinal_words(n % 100);
    }
    const int last2 = std::abs(n) % 100, last = std::abs(n) % 10;
    const char* suffix = (last2 >= 11 && last2 <= 13) ? "th" : last == 1 ? "st" : last == 2 ? "nd" : last == 3 ? "rd" : "th";
    return std::to_string(n) + suffix;
}

std::string record_words(int wins, int losses, int ties)
{
    auto n = [](int x) { return x == 0 ? std::string("oh") : number_words(x); }; // "nine and oh", "oh and four"
    if (ties > 0) return n(wins) + ", " + n(losses) + " and " + n(ties);
    return n(wins) + " and " + n(losses);
}

std::string season_yards_words(int yards)
{
    if (yards < 100) return number_words(yards) + (yards == 1 ? " yard" : " yards"); // exact under a hundred
    const int h = yards / 100;
    // close to the next hundred, a crew says "nearly" (290: "nearly three hundred", not "over two hundred")
    if (yards % 100 >= 80 && h + 1 < 20 && h + 1 != 10) return "nearly " + number_words(h + 1) + " hundred yards";
    if (yards % 100 >= 80 && h + 1 == 10) return "nearly a thousand yards";
    const std::string over = yards % 100 == 0 ? std::string() : std::string("over ");
    if (h >= 10 && h % 10 == 0) return over + (h == 10 ? std::string("a") : number_words(h / 10)) + " thousand yards";
    return over + (h == 1 ? std::string("a") : number_words(h)) + " hundred yards";
}

std::string capitalise(std::string s)
{
    // The first letter, and the first letter after each sentence's end (". ", "! ", "? "; not an ellipsis): a token
    // can start a sentence ("... Hightower. {gain}." -> "About two.").
    bool start = true;
    for (std::size_t i = 0; i < s.size(); ++i) {
        char& c = s[i];
        if (start) {
            if (c >= 'a' && c <= 'z') c = static_cast<char>(c - 'a' + 'A');
            if (c != ' ' && c != '"' && c != '\'') start = false;
        }
        const bool ellipsis = i >= 2 && s[i - 1] == '.' && s[i - 2] == '.';
        if ((c == '.' || c == '!' || c == '?') && i + 1 < s.size() && s[i + 1] == ' ' && !ellipsis) start = true;
    }
    return s;
}

Spotted spot_distance(double y)
{
    if (y < 1.5) return {"about a yard", 0.5, 1.5};
    if (y < 9.5) {
        const int n = static_cast<int>(std::lround(y));
        return {"about " + number_words(n), n - 0.5, n + 0.5};
    }
    const int five = static_cast<int>(std::lround(y / 5)) * 5;
    if (y < five - 0.5) return {"nearly " + number_words(five), five - 2.5, five - 0.5};
    if (y < five + 0.5) return {"about " + number_words(five), five - 0.5, five + 0.5};
    return {"just over " + number_words(five), five + 0.5, five + 2.5};
}

Spotted spot_gain(double y)
{
    if (y > -0.5 && y < 0.5) return {"no gain", -0.5, 0.5};
    if (y > 0) return spot_distance(y);
    Spotted s = spot_distance(-y);
    return {"a loss of " + s.text, -s.hi, -s.lo};
}

Spotted exact_gain(double y)
{
    const int n = static_cast<int>(std::lround(y));
    if (n == 0) return {"no gain", -0.5, 0.5};
    const int a = std::abs(n);
    const std::string yards = a == 1 ? "a yard" : number_words(a) + " yards";
    if (n > 0) return {yards, n - 0.5, n + 0.5};
    return {"a loss of " + yards, n - 0.5, n + 0.5};
}

Spotted hedge_gain(double y)
{
    const int lo = static_cast<int>(std::floor(y));
    if (lo <= 0) return {"no more than a yard", y < 0 ? std::floor(y) : 0.0, 1.0};
    const std::string a = lo == 1 ? "about a yard" : "about " + number_words(lo);
    return {a + ", maybe " + number_words(lo + 1), double(lo), double(lo + 1)};
}

Spotted size_gain(double y, int variant)
{
    if (y <= -0.5) return {"a loss", -1e9, -0.5};
    if (y < 0.5) return {"no gain", -0.5, 0.5};
    if (y < 4.5) return {variant % 2 ? "a little gain" : "a short gain", 0.5, 4.5};
    if (y < 9.5) return {"a decent gain", 4.5, 9.5};
    if (y < 19.5) return {variant % 2 ? "a good gain" : "a nice gain", 9.5, 19.5};
    if (y < 34.5) return {"a big gain", 19.5, 34.5};
    return {"a huge gain", 34.5, 1e9};
}

std::string own_side(const std::string& text, const std::string& team_a, const std::string& team_b)
{
    static const char* const kSpotNumbers[] = {"one",      "two",     "three",     "four",     "five",     "six",     "seven",
                                           "eight",    "nine",    "ten",       "eleven",   "twelve",   "thirteen", "fourteen",
                                           "fifteen",  "sixteen", "seventeen", "eighteen", "nineteen", "twenty",  "thirty",
                                           "forty"};
    std::string out = text;
    for (int t = 0; t < 2; ++t) {
        const std::string& team = t == 0 ? team_a : team_b;
        const std::string& other = t == 0 ? team_b : team_a;
        if (team.empty()) continue;
        const std::string spot = "the " + team + " ";
        std::size_t sentence = 0;
        for (std::size_t i = 0; i < out.size();) {
            const std::size_t at = out.find(spot, i);
            if (at == std::string::npos) break;
            // the sentence this spot is in starts after the last ". ", "! " or "? " before it
            sentence = 0;
            for (std::size_t k = at; k-- > 1;)
                if ((out[k - 1] == '.' || out[k - 1] == '!' || out[k - 1] == '?') && out[k] == ' ') {
                    sentence = k + 1;
                    break;
                }
            const std::size_t named = out.find(team, sentence);
            bool number = false;
            for (const char* n : kSpotNumbers)
                number = number || out.compare(at + spot.size(), std::strlen(n), n) == 0;
            // or named later in the same sentence, with the other team nowhere in it: "From their own forty-four, the
            // Forge start a new drive", not "From the Forge forty-four, the Forge ..." (week 14 replay, 2026-12-04)
            std::size_t end = out.size();
            for (std::size_t k = at + spot.size(); k + 1 < out.size(); ++k)
                if ((out[k] == '.' || out[k] == '!' || out[k] == '?') && out[k + 1] == ' ') {
                    end = k;
                    break;
                }
            const std::size_t later = out.find(team, at + spot.size());
            const std::size_t rival = other.empty() ? std::string::npos : out.find(other, sentence);
            const bool after = later < end && (rival == std::string::npos || rival >= end);
            if (number && (named < at || after)) {
                out.replace(at, spot.size(), "their own ");
                i = at + 10;
            } else {
                i = at + spot.size();
            }
        }
    }
    return out;
}

std::string spot_words(int yl, const std::string& offense, const std::string& defence)
{
    if (yl == 50) return "midfield";
    if (yl < 50) return "the " + offense + " " + number_words(yl);
    return "the " + defence + " " + number_words(100 - yl);
}

std::string down_distance_words(int down, int distance, int yardline)
{
    const bool goal = yardline + distance >= 100;
    return ordinal_words(down) + " and " + (goal ? std::string("goal") : number_words(distance));
}

std::string clock_words(double seconds)
{
    // The clock as the screen shows it (whole seconds, down), and as a crew says it: rounded above two minutes
    // ("just over nine minutes left"; reviews 2026-12-01), to the second under them.
    const int s = static_cast<int>(std::floor(seconds));
    if (s >= 120) {
        const int m = s / 60, r = s % 60;
        if (r < 10) return number_words(m) + " minutes left";
        if (r < 25) return "just over " + number_words(m) + " minutes left";
        if (r < 40) return number_words(m) + " and a half minutes left";
        return "just under " + number_words(m + 1) + " minutes left";
    }
    if (s == 60) return "a minute left";
    if (s >= 60) return "a minute and " + number_words(s - 60) + (s == 61 ? " second left" : " seconds left");
    return s == 1 ? std::string("one second left") : number_words(s) + " seconds left";
}

std::string score_words(int a, int b)
{
    if (a == b) return "tied at " + number_words(a);
    const std::string x = a == 0 ? "nothing" : number_words(a), y = b == 0 ? "nothing" : number_words(b);
    return x + " to " + y;
}

int zone_of(double y)
{
    const double ay = std::abs(y);
    if (ay <= kHash) return 0;
    if (ay < kHalfWidth - kNumbers) return 1;
    return 2;
}

std::string side_words(double y)
{
    if (std::abs(y) <= kHash) return "middle";
    return y > 0 ? "left" : "right";
}

std::string zone_words(double y)
{
    switch (zone_of(y)) {
    case 0: return "over the middle";
    case 1: return "on the " + side_words(y);
    default: return "toward the " + side_words(y) + " sideline";
    }
}

std::string throw_where_words(double air, double y)
{
    const int z = zone_of(y);
    const std::string side = side_words(y);
    if (air >= 20) return z == 0 ? "deep over the middle" : z == 1 ? "deep to the " + side : "deep down the " + side + " sideline";
    if (air >= 10) return z == 0 ? "over the middle" : z == 1 ? "downfield to the " + side : "down the " + side + " sideline";
    return z == 0 ? "short over the middle" : z == 1 ? "short to the " + side : "out to the " + side;
}

std::string route_words(int r)
{
    static const char* const names[] = {"the go route", "a slant", "the out", "a dig", "the post", "the corner route", "a curl",
                                        "the hitch", "the flat", "the seam", "a drag", "the shallow cross", "the deep dig",
                                        "the option route", "the stick-nod", "the bubble screen", "the screen", "the screen",
                                        "the swing route"};
    return r >= 0 && r < static_cast<int>(sizeof names / sizeof names[0]) ? names[r] : "the route";
}

std::string coverage_words(int c)
{
    static const char* const names[] = {"man with a single safety", "cover two", "cover three", "cover three match",
                                        "tampa two", "quarters", "a two-read look", "two-man", "cover zero", "a fire zone",
                                        "cover six"};
    return c >= 0 && c < static_cast<int>(sizeof names / sizeof names[0]) ? names[c] : "zone";
}

std::string move_words(int m)
{
    static const char* const names[] = {"move", "jump cut", "spin move", "stiff-arm", "lowered shoulder", "dive"};
    return m >= 0 && m < static_cast<int>(sizeof names / sizeof names[0]) ? names[m] : "move";
}

std::string foul_words(int f)
{
    static const char* const names[] = {"a flag", "a false start", "offside", "offensive holding", "defensive holding",
                                        "illegal contact", "defensive pass interference", "offensive pass interference"};
    return f >= 0 && f < static_cast<int>(sizeof names / sizeof names[0]) ? names[f] : "a flag";
}

} // namespace fcall
