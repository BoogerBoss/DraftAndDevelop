// Made-up names (#110): tuning games and the 3D game before management feeds the booth real ones.
#include "footballcall/booth.h"

namespace fcall {

namespace {
const char* const kFirst[] = {"Marcus", "Dell", "Terrell", "Jalen", "Danny", "Andre", "Cole", "Isaiah", "Tavon", "Malik", "Brent", "Quincy",
                              "Ray", "Devin", "Owen", "Caleb", "Trey", "Nate", "Elijah", "Grant", "Hollis", "Javon", "Kendall", "Luis",
                              "Mason", "Nico", "Pierce", "Rashad", "Silas", "Tobias", "Wade", "Xavier"};
const char* const kLast[] = {"Dellane", "Okafor", "Whitcomb", "Ruiz", "Kessler", "Brandt", "Mercer", "Pryce", "Halvorsen", "Abernathy", "Boateng", "Castellano", "Driscoll", "Esposito", "Fairweather", "Gunderson", "Hightower", "Ingram", "Jankowski", "Kowalczyk", "Lindqvist", "Marchetti", "Nwosu", "Oyelaran", "Pemberton", "Quarles", "Rasmussen", "Sorensen", "Thibodeaux", "Underwood", "Vasquez", "Wexler", "Yarborough", "Zielinski", "Achterberg", "Balogun", "Coldwell", "Dunleavy", "Ekwueme", "Falkner", "Gallardo", "Haverford", "Iwuchukwu", "Jeffcoat", "Kilbride", "Langford", "Mbeki", "Nordquist", "Ostrowski", "Pettigrew", "Quintero", "Redfield", "Stallworth", "Tremblay", "Ulrich", "Valentine", "Whitlock", "Ybarra", "Zamora", "Ashby", "Bellamy", "Crenshaw", "Delacroix", "Easterling", "Fontaine", "Galloway", "Holcomb", "Ivory", "Jessup", "Kincaid", "Lockhart", "Mayweather", "Northcutt", "Ogletree", "Prescott", "Rutledge", "Sandoval", "Templeton", "Upshaw", "Vance", "Winslow", "Yeager", "Zeller", "Arceneaux", "Blackwood", "Cartwright", "Dorsey", "Eldridge", "Finnegan", "Galbraith", "Hargrove"};
constexpr int kNF = sizeof kFirst / sizeof kFirst[0], kNL = sizeof kLast / sizeof kLast[0];
static_assert(kNL >= 2 * (fsim::kPeople + 3), "every person on both teams needs his own surname");

int name_index(int team, int person, int salt, int n)
{
    const unsigned h = static_cast<unsigned>((team * 131 + (person + 7) * 977 + salt * 7919) * 2654435761u);
    return static_cast<int>((h >> 7) % static_cast<unsigned>(n));
}
// Every (team, person) its own surname: people (kPeople, plus the kicker and punter) x 2 teams fit the list, and a
// stride coprime with its length visits each name once.
std::string last_of(int team, int p) { return kLast[((team * (fsim::kPeople + 3) + (p + 3)) * 37) % kNL]; }
std::string first_of(int team, int p) { return kFirst[name_index(team, p, 2, kNF)]; }
} // namespace

void placeholder_names(BoothInfo& info)
{
    info.full_name = [](int t, int p) { return first_of(t, p) + " " + last_of(t, p); };
    info.last_name = [](int t, int p) { return last_of(t, p); };
}

} // namespace fcall
