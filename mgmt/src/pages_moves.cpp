// The Moves batch's pages (plan step 6): built with their batch.

#include "pages_common.h"

namespace fmgmt::ui::pg {

bool moves_page(const GameSession&, Page&, const PageArgs&) { return false; }

bool moves_act(GameSession&, const std::string&, const std::vector<std::string>&, std::string&) { return false; }

} // namespace fmgmt::ui::pg
