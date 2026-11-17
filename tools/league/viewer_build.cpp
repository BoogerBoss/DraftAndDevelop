#include "viewer_build.h"

#include <filesystem>
#include <fstream>
#include <sstream>
#include <stdexcept>

#include "footballmgmt/export.h"

namespace freport {

namespace {

std::string read(const std::string& path)
{
    std::ifstream in(path, std::ios::binary);
    if (!in) throw std::runtime_error("viewer file not found: " + path);
    std::ostringstream ss;
    ss << in.rdbuf();
    return ss.str();
}

void replace_all(std::string& s, const std::string& from, const std::string& to)
{
    for (std::size_t pos = 0; (pos = s.find(from, pos)) != std::string::npos; pos += to.size()) s.replace(pos, from.size(), to);
}

void replace_once(std::string& html, const std::string& marker, const std::string& content)
{
    const auto pos = html.find(marker);
    if (pos == std::string::npos) throw std::runtime_error("viewer template is missing marker " + marker);
    html.replace(pos, marker.size(), content);
}

} // namespace

std::size_t build_viewer(const std::string& viewerDir, const std::map<std::string, fmgmt::OJson>& files, const std::string& outHtml)
{
    std::string html = read(viewerDir + "/template.html");
    std::string js;
    for (const char* f : {"charts.js", "viewer.js", "views.js", "views36.js"}) js += read(viewerDir + "/" + f) + "\n"; // order matters
    std::string data;
    for (const auto& [rel, doc] : files) { // std::map: sorted by path, like build_viewer.py
        std::string id = rel.substr(0, rel.size() - 5); // drop ".json"
        replace_all(id, "/", "-");
        std::string text = fmgmt::dump_json(doc);
        replace_all(text, "</", "<\\/");       // cannot close the script tag early
        replace_all(text, "<!--", "<\\u0021--");
        data += "<script type=\"application/json\" id=\"data-" + id + "\">" + text + "</script>\n";
    }
    if (!data.empty()) data.pop_back();
    replace_once(html, "/*@@CSS@@*/", read(viewerDir + "/viewer.css"));
    replace_once(html, "//@@JS@@", js.substr(0, js.size() - 1));
    replace_once(html, "<!--@@DATA@@-->", data);
    std::filesystem::create_directories(std::filesystem::path(outHtml).parent_path());
    std::ofstream out(outHtml, std::ios::binary);
    out << html;
    if (!out) throw std::runtime_error("could not write " + outHtml);
    return html.size();
}

} // namespace freport
