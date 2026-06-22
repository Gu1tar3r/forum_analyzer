#ifndef COMMENT_H
#define COMMENT_H

#include <string>

struct Comment {
    int id;
    std::string content;
    int parent_id;
    bool has_sensitive;
    std::string filtered_content;
    double pagerank;

    Comment() : id(0), parent_id(-1), has_sensitive(false), pagerank(0.0) {}
    Comment(int _id, const std::string& _content, int _parent_id)
        : id(_id), content(_content), parent_id(_parent_id),
          has_sensitive(false), filtered_content(""), pagerank(0.0) {}
};

#endif // COMMENT_H