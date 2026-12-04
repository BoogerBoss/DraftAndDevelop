// The Team batch's pages (plan step 6): built with their batch.

#include "pages_common.h"

namespace fmgmt::ui::pg {

bool team_page(const GameSession&, Page&, const PageArgs&) { return false; }

bool team_act(GameSession&, const std::string&, const std::vector<std::string>&, std::string&) { return false; }

} // namespace fmgmt::ui::pg
