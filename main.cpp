/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: edubois- <edubois-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/24 14:02:11 by edubois-          #+#    #+#             */
/*   Updated: 2025/11/25 14:05:38 by edubois-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Bot.hpp"

std::string get_project( std::string json, size_t occ_pos)
{
    // 1) Remonter au début du bloc JSON
    size_t start = json.rfind("{", occ_pos);
    if (start == std::string::npos)
        return "";

    // 2) Chercher le champ "project" *dans ce bloc*
    const std::string key = "\"project\": \"";
    size_t proj_pos = json.find(key, start);
    if (proj_pos == std::string::npos)
        return "";

    proj_pos += key.size(); // se placer juste après le dernier guillemet

    // 3) Trouver la fin du nom du projet
    size_t end = json.find("\"", proj_pos);
    if (end == std::string::npos)
        return "";

    return json.substr(proj_pos, end - proj_pos);
}

std::string get_bearer()
{
    system("curl -s -X POST \
        --data \"grant_type=client_credentials&client_id=u-s4t2ud-8de6e2a010f1aec1b3125cc5e1009367c1f54f31dc284b249b097cc1557824ab&client_secret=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\" \
        https://api.intra.42.fr/oauth/token > \"Auth token\"");

    std::ifstream file("Auth token");
    std::string line;
    std::string json;

    while (std::getline(file, line))
        json += line;

    const std::string key = "\"access_token\"";
    size_t proj_pos = json.find(key);
    if (proj_pos == std::string::npos)
        return "";
    proj_pos += key.size() + 2;
    size_t end = json.find("\"", proj_pos);
    if (end == std::string::npos)
        return "";

    remove("Auth token");
    return json.substr(proj_pos, end - proj_pos);
}

void fill_data(std::map<std::string, Info> &tab, const std::string &project)
{
    std::ifstream file("Time.json");
    std::string line;
    std::string json;

    while (std::getline(file, line))
        json += line;
    
    auto project_it = json.find(project);
    json = json.substr(project_it, json.length());
    json += project_it;
    std::string key = "\"marked\"";
    auto it = json.find(key);
    tab[project].marked = (bool)(json[it + key.size() + 2] == 't');

    key = "created_at";
    it = json.find(key);
    std::string iso = json.substr(it + key.size() + 4, 10);
    int year  = atoi(iso.substr(0, 4).c_str());
    int month = atoi(iso.substr(5, 2).c_str());
    int day   = atoi(iso.substr(8, 2).c_str());


    key = "\"mark\"";
    it = json.find(key);
    tab[project].validated = (bool)(json[it + key.size() + 2] != '0');

    struct tm t;
    memset(&t, 0, sizeof(t));
    t.tm_year = year - 1900; // tm_year = années depuis 1900
    t.tm_mon  = month - 1;   // tm_mon = 0–11
    t.tm_mday = day;
    tab[project].created_at = mktime(&t);

    key = "marked_at";
    it = json.find(key);
    iso = json.substr(it + key.size() + 4, 10);
    year  = atoi(iso.substr(0, 4).c_str());
    month = atoi(iso.substr(5, 2).c_str());
    day   = atoi(iso.substr(8, 2).c_str());

    memset(&t, 0, sizeof(t));
    t.tm_year = year - 1900; // tm_year = années depuis 1900
    t.tm_mon  = month - 1;   // tm_mon = 0–11
    t.tm_mday = day;
    tab[project].marked_at = mktime(&t);
}

int days_since(time_t ts)
{
    time_t now = time(NULL);
    double diff = difftime(now, ts);  // en secondes
    return (int)(diff / 86400);       // 86400 sec = 1 jour
}

std::string human_duration(time_t duration)
{
    int days  = duration / 86400;        // jours
    int months = days / 30;              // mois approximatifs
    int years  = days / 365;             // années approximatives

    // Années
    if (years >= 1)
    {
        char buf[64];
        sprintf(buf, "%d year%s", years, (years > 1 ? "s" : ""));
        return std::string(buf);
    }

    // Mois
    if (months >= 1)
    {
        char buf[64];
        sprintf(buf, "%d month%s", months, (months > 1 ? "s" : ""));
        return std::string(buf);
    }

    // Jours
    char buf[64];
    sprintf(buf, "%d day%s", days, (days > 1 ? "s" : ""));
    return std::string(buf);
}


void    roast(std::map<std::string, Info> tab)
{
    std::string bestKey;
    int maxNb = -1;
    
    for (std::map<std::string, Info>::iterator it = tab.begin(); it != tab.end(); ++it)
    {
        if (it->second.nb > maxNb)
        {
            maxNb = it->second.nb;
            bestKey = it->first;
        }
    }
    std::cout << "LOL, that guy really tried " << YELLOW <<bestKey << YELLOW << " " << RED <<maxNb << " times" << RESET << ", is that guy even real💀??" << std::endl;

    std::string s_bestKey;
    maxNb = -1;
    for (std::map<std::string, Info>::iterator it = tab.begin(); it != tab.end(); ++it)
    {
        if (it->second.nb > maxNb && it->first != bestKey)
        {
            maxNb = it->second.nb;
            s_bestKey = it->first;
        }
    }
    std::cout << "AIN'T NO WAY IT TOOK BRO " << RED <<maxNb << " tries " << RESET << "to validate "  << YELLOW << s_bestKey << RESET <<  ", who's that guy ??🦧🦧" << std::endl<< std::endl<< std::endl;

    bool registered = false;
    for (std::map<std::string, Info>::iterator it = tab.begin(); it != tab.end(); ++it)
    {
        if (!it->second.marked)
        {
            std::cout << "Bro still hasn't done " << YELLOW << it->first << RESET << " in " << RED << days_since(it->second.created_at) << " days, " << RESET << "what the hell is he doing ??" << std::endl;
            registered = true;
        }
    }
    if (!registered)
        std::cout << "Bro is not registered to any project ?! What the hell is he doing ??\n" << std::endl<< std::endl;

    time_t max_time = -1;
    for (std::map<std::string, Info>::iterator it = tab.begin(); it != tab.end(); ++it)
    {
        if (it->second.validated &&  it->second.marked && it->second.marked_at - it->second.created_at > max_time)
        {
            max_time = it->second.marked_at - it->second.created_at;
            bestKey = it->first;
        }
    }
    std::cout << "\nHow did it took bro " << RED << human_duration(max_time) << RESET << " to validate " << YELLOW << bestKey  << RESET<< "?! How did bro struggle this much !?!" <<std::endl;
    max_time = -1;
    for (std::map<std::string, Info>::iterator it = tab.begin(); it != tab.end(); ++it)
    {
        if (it->second.validated && it->second.marked && it->second.marked_at - it->second.created_at > max_time && it->first != bestKey)
        {
            max_time = it->second.marked_at - it->second.created_at;
            s_bestKey = it->first;
        }
    }
    std::cout << "Serioulsy ??? " << RED << human_duration(max_time) << RESET << " to make " << YELLOW << s_bestKey << RESET << " how is it possible??\n" << std::endl<< std::endl;

    for (std::map<std::string, Info>::iterator it = tab.begin(); it != tab.end(); ++it)
    {
        if (!it->second.validated && it->second.marked)
            std::cout << "How did bro " << RED << "failed " << YELLOW << it->first  << RESET << " ?!"<< std::endl;
    }

}

int main(int argc, char **argv)
{
    if (argc != 2)
    {
        std::cout << "Usage ./a.out <42-login>" << std::endl;
        return 0;
    }
    std::string BEARER = get_bearer();
    // std::cout<< "BEARER = "<< BEARER << std::endl << std::endl << std::endl << std::endl ;

    std::string payload = "curl -s -H \"Authorization: Bearer "+BEARER+ "\" \
  https://api.intra.42.fr/v2/users/"+argv[1]+"/projects_users \
  | jq '.[] | {project: .project.name, occurrence: .occurrence, mark: .final_mark, status: .status}' > Occu.json";

    system(payload.c_str());

    std::ifstream file("Occu.json");
    std::string line;
    std::string json;

    while (std::getline(file, line))
        json += line;
    if (json.empty())
    {
        std::cerr << "Could not find " << argv[1] << "!" << std::endl; 
        return 0;
    }
    std::string key = "occurrence";


    std::map<std::string, Info> tab;
    auto it = json.find(key);
    // std::cout << "json = " << json << std::endl<< std::endl<< std::endl<< std::endl;
    Info info;
    while (it != std::string::npos)
    {
        std::string project = get_project(json, it);
        if (project.empty())
            break ;
        int nb = json[it + key.size() + 3] - '0';
        if (isdigit(json[it + key.size() + 4]))
            nb = nb * 10 + json[it + key.size() + 4] - '0';
        info.nb = ++nb;
        tab[project] = info;        
        it = json.find(key, it + key.size());
    }

    //fill_Data
    BEARER = get_bearer();


    payload = "curl -s -H \"Authorization: Bearer " + BEARER + "\" \
    'https://api.intra.42.fr/v2/users/" + argv[1] + "/projects_users' \
    | jq '.[]| {project_name: .project.name, marked: .marked, mark: .final_mark, marked_at: .marked_at, created_at: .created_at}' > Time.json";

    system(payload.c_str());
    for (std::map<std::string ,Info>::iterator it = tab.begin(); it != tab.end(); it++)
        fill_data(tab, it->first);
    remove("Time.json");
    remove("Occu.json");
        // 
    // for (std::map<std::string ,Info>::iterator it = tab.begin(); it != tab.end(); it++)
    // {
    // std::cout << "-----------------------------\n";
    // std::cout << "Project:     " << it->first << "\n";
    // std::cout << "validated:      " << (it->second.validated ? "true" : "false") << "\n";
    // std::cout << "try:          " << it->second.nb << "\n";
    // std::cout << "marked:      " << (it->second.marked ? "true" : "false") << "\n";
    // std::cout << "created_at:  " << it->second.created_at << "\n";
    // std::cout << "marked_at:   " << it->second.marked_at << "\n";
    // std::cout << "-----------------------------\n\n";
    // }

    roast(tab);
}



