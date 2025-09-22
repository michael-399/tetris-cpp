#include "tetris.hpp"
// ---- Piece Class Definitions ----
//default constructor
piece::piece() : m_side(0), m_color(0), m_grid(nullptr) {}

piece::piece(uint32_t s, uint8_t c){
    if(c==0){
        throw tetris_exception("wrong input");
    }
    if(!(s>0 &&(s & (s-1))==0)){
        throw tetris_exception("wrong input");
    }
    m_side = s;
    m_color = c;
    m_grid = new bool*[m_side];
    for (uint32_t i = 0; i < m_side; ++i) {
        m_grid[i] = new bool[m_side];
        for(uint32_t j = 0; j < m_side; j++){
            m_grid[i][j] = false;
        }        
    }
}
//deep copy constuctor
piece::piece(const piece& rhs) : m_side(rhs.m_side), m_color(rhs.m_color) {
    m_grid = new bool*[m_side];
    for (uint32_t i = 0; i < m_side; ++i) {
        m_grid[i] = new bool[m_side];
    }
    for(uint32_t i = 0; i < m_side; i++){
        for(uint32_t j = 0; j < m_side; j++){
            m_grid[i][j] = rhs.m_grid[i][j];
        }
    }
}

//move constructor  
piece::piece(piece&& rhs) : m_side(rhs.m_side), m_color(rhs.m_color), m_grid(rhs.m_grid){
    rhs.m_side = 0;
    rhs.m_color = 0;
    rhs.m_grid = nullptr;
}

piece::~piece() {
    if(m_grid){
        for (uint32_t i = 0; i < m_side; ++i) {
            delete[] m_grid[i];
        }
        delete[] m_grid;
    }
}

//deep copy assigment
piece& piece::operator=(const piece& rhs) {
    if (this != &rhs) {
        if(m_side){
            for (uint32_t i = 0; i < m_side; ++i) {
                delete[] m_grid[i];
            }
            delete[] m_grid;
        }
        m_side = rhs.m_side;
        m_color = rhs.m_color;
        m_grid = new bool*[m_side];
        for (uint32_t i = 0; i < m_side; ++i) {
            m_grid[i] = new bool[m_side];
        }
        for(uint32_t i = 0; i < m_side; i++){
            for(uint32_t j = 0; j < m_side; j++){
                m_grid[i][j] = rhs.m_grid[i][j];
            }
        }
    }
    return *this;
}
//move assignment
piece& piece::operator=(piece&& rhs) {
    if(m_side && this != &rhs){
        for (uint32_t i = 0; i < m_side; ++i) {
            delete[] m_grid[i];
        }
        delete[] m_grid;
    }
    m_side = rhs.m_side;
    m_color = rhs.m_color;
    m_grid = rhs.m_grid;
    rhs.m_side = 0;
    rhs.m_color = 0;
    rhs.m_grid = nullptr;
    return *this;
}

bool piece::operator()(uint32_t i, uint32_t j) const {
    if(i >= m_side || j >= m_side) throw tetris_exception{"out of bounds"};
    return m_grid[i][j];
}

bool& piece::operator()(uint32_t i, uint32_t j){
    if(i >= m_side || j >= m_side) throw tetris_exception{"out of bounds"};
    return m_grid[i][j];
}

uint32_t piece::side() const { return m_side; }

int piece::color() const { return m_color; }

bool piece::empty() const {
    for(uint32_t i = 0; i < m_side; i++){
        for(uint32_t j = 0; j < m_side; j++){
            if(m_grid[i][j] == 1) {
                return false;
            }
        }
    }
    return true;
}

bool piece::full() const {
    if(m_side == 0) return false;
    for(uint32_t i = 0; i < m_side; i++){
        for(uint32_t j = 0; j < m_side; j++){
            if(m_grid[i][j] == false) return false;
        }
    }
    return true;
}

bool piece::empty(uint32_t i, uint32_t j, uint32_t s) const {
    if(i + s > m_side || j + s > m_side) throw tetris_exception{"out of bounds"};
    for(uint32_t r = i; r < i + s; r++){
        for(uint32_t c = j; c < j  + s; c++){
            if(m_grid[r][c] == true) {
                return false;
            }
        }
    }
    return true;
}

bool piece::full(uint32_t i, uint32_t j, uint32_t s) const {
    if(i + s > m_side || j + s > m_side) throw tetris_exception{"out of bounds"};
    for(uint32_t r = i; r < i + s; r++){
        for(uint32_t c = j; c < j + s; c++){
            if(m_grid[r][c] == false) return false;
        }
    }
    return true;
}

void piece::rotate(){
    bool** tmp = new bool*[m_side];
    for (uint32_t i = 0; i < m_side; ++i) {
        tmp[i] = new bool[m_side];
    }
    for(uint32_t i = 0; i < m_side; i++){
        for(uint32_t j = 0; j < m_side; j++){
            tmp[j][m_side-i-1] = m_grid[i][j];
        }
    }
    for (uint32_t i = 0; i < m_side; ++i) {
        delete[] m_grid[i];
    }
    delete[] m_grid;
    m_grid = tmp;
}

void piece::cut_row(uint32_t i){
    if(i >= m_side) throw tetris_exception{"out of bounds"};
    for(uint32_t j = 0; j < m_side; j++) m_grid[i][j] = 0;
    for(uint32_t r = i; r > 0; r--){
        for(uint32_t j = 0; j < m_side; j++){
            m_grid[r][j] = m_grid[r-1][j];
        }
    }
    for(uint32_t j = 0; j < m_side; j++) m_grid[0][j] = 0;
}

bool piece::operator==(const piece& rhs) const {
    if (m_side != rhs.m_side || m_color != rhs.m_color) {
        return false;
    }
    for (uint32_t i = 0; i < m_side; ++i) {
        for (uint32_t j = 0; j < m_side; ++j) {
            if (m_grid[i][j] != rhs.m_grid[i][j]) {
                return false;
            }
        }
    }
    return true;
}

bool piece::operator!=(const piece& rhs) const {
    if (m_side != rhs.m_side || m_color != rhs.m_color) {
        return true;
    }
    for (uint32_t i = 0; i < m_side; ++i) {
        for (uint32_t j = 0; j < m_side; ++j) {
            if (m_grid[i][j] != rhs.m_grid[i][j]) {
                return true;
            }
        }
    }
    return false;
}

std::string tranform(uint32_t x, uint32_t y, uint32_t s, const piece& p){
    if(p.empty(x,y,s)){
        return "[]";
    } else if(p.full(x,y,s)) return "()";
    uint32_t half = s/2;
    return "("+tranform(x,y,half,p)+tranform(x,y+half,half,p)+tranform(x+half,y,half,p)+tranform(x+half,y+half,half,p)+")";
}

std::ostream& operator<<(std::ostream& os, const piece& p) {
    os << p.side() << " " << p.color() << ' ';
    os << tranform(0,0,p.side(),p);
    return os;
}
//parser
void parseStructure(std::istream& is, piece& p, int x, int y, int size) {
    if(size <= 0) return;
    char c;
    is >> c;
    is.putback(c);
    is >> c;
    if(c != '(' && c != '[') throw tetris_exception{"wrong input, exppected ( or ["};
    if (c == '[') { // Empty quadrant
        for (int i = x; i < x + size; ++i) {
            for (int j = y; j < y + size; ++j) {
                p(uint32_t(i),uint32_t(j)) = false;
            }
        }
        is >> c; // Consume ']'
        is.putback(c);
        is >> c;
        if(c != ']') throw tetris_exception{"wrong input, exppected ]"};
    } 
    else if (c == '(') { // Recursively parse the four quadrants
        is >> c;
        is.putback(c);
        is >> c;
        if(c != '(' && c != '[' && c != ')') throw tetris_exception{"wrong input, exppected (, ) or ["};
        if(c == ')'){
            for (int i = x; i < x + size; ++i) {
                for (int j = y; j < y + size; ++j) {
                    p(uint32_t(i),uint32_t(j)) = true;
                }
            }
        } else{
            is.putback(c);
            int half = size / 2;
            parseStructure(is, p, x, y, half);              // Top-Left
            parseStructure(is, p, x, y + half, half);        // Top-Right
            parseStructure(is, p, x + half, y, half);        // Bottom-Left
            parseStructure(is, p, x + half, y + half, half); // Bottom-Right
            is >> c;// consume ')'
            is.putback(c);
            is >> c;
            if(c != ')') throw tetris_exception{"wrong input, exppected )"};
        }
    } 
}

// Overloading >> to read a piece
std::istream& operator>>(std::istream& is, piece& p) {
    int side = 0;
    is >> side;        
    if(is.fail()){
        throw tetris_exception{"wrong input"};
    }
    int color = 0;
    is >> color;
    if(is.fail()){
        throw tetris_exception{"wrong input"};
    }
    if(side < 1 || color < 0 || color > 255) tetris_exception{"wrong input"};
    p = piece(uint32_t(side),uint8_t(color));
    try {
        parseStructure(is, p, 0, 0, side);
    } catch(...){
        throw tetris_exception{"wrong input"};
    }    
    return is;
}

void piece::print_ascii_art(std::ostream& os) const{
    for(uint32_t j = 0; j < m_side+2; j++){
        os << '-';
    }
    os << '\n';
    for(uint32_t i = 0; i < m_side; i++){
        os << '|';
        for(uint32_t j = 0; j < m_side; j++){
            if(m_grid[i][j]){
                os << "\033[48;5;" << m_color << "m" << ' ' << "\033[m";
            } else{
                os << ' ';
            }
        }
        os << '|' << '\n';
    }
    for(uint32_t j = 0; j < m_side+2; j++){
        os << '-';
    }
    os << '\n';
}


// ---- Tetris Class Definitions ----

//Default constructor
tetris::tetris() : m_score(0), m_width(0), m_height(0), m_field(nullptr) {};

tetris::tetris(uint32_t w, uint32_t h, uint32_t s) : m_score(s), m_width(w), m_height(h) {
    if(m_width == 0 || m_height == 0) throw tetris_exception{"wrong dimension"};
    m_field = nullptr;
}
//Copy constructor    
tetris::tetris(const tetris& rhs) : m_score(rhs.m_score), m_width(rhs.m_width), m_height(rhs.m_height), m_field(nullptr){
    node** curr = &m_field;
    for(auto it = rhs.begin(); it != rhs.end(); ++it){
        *curr=new node{*it , nullptr};
        curr=&((*curr)->next);
    }
}
//Move constructor
tetris::tetris(tetris&& rhs): m_score(rhs.m_score), m_width(rhs.m_width), m_height(rhs.m_height), m_field(rhs.m_field)  {
    // Leave the source object in a valid empty state
    rhs.m_width = 0;
    rhs.m_height = 0;
    rhs.m_score = 0;
    rhs.m_field = nullptr;
}

tetris::~tetris() {
    node* current = m_field;
    while (current != nullptr) {
        node* next = current->next;  // Save next pointer before deletion
        delete current;             // Delete current node
        current = next;             // Move to next node
    }
}
//Copy assignment
tetris& tetris::operator=(tetris const& rhs){
    if(this!=&rhs){
        m_height=rhs.m_height;
        m_width=rhs.m_width;
        m_score=rhs.m_score;

        //clear m_field
        node* curr = m_field;
        while(curr){
            node* temp = curr;
            curr = curr->next;
            delete temp;
        }
        m_field=nullptr;
        //copy rhs
        node** curr_ins = &m_field;
        for(auto it = rhs.begin(); it!=rhs.end(); it++){
            *curr_ins=new node{*it, nullptr};
            curr_ins=&((*curr_ins)->next);
        }
    }
    return *this;
}

//move assignment
tetris& tetris::operator=(tetris&& rhs){
    if (this == &rhs) {
        return *this;
    }
    if (this != &rhs) {
        node* current = m_field;
        while (current) {
            node* next = current->next;
            delete current;
            current = next;
        }
        m_field = nullptr;

        // Move resources
        m_field = rhs.m_field;
        m_score = rhs.m_score;
        m_width = rhs.m_width;
        m_height = rhs.m_height;

        // Reset rhs to a valid state
        rhs.m_field = nullptr;
        rhs.m_score = 0;
        rhs.m_width = 0;
        rhs.m_height = 0;
    }
    return *this;
}

bool tetris::operator==(tetris const& rhs) const{
    if (m_score != rhs.m_score || m_width != rhs.m_width || m_height != rhs.m_height) return false;
    node* current = m_field;
    node* rhs_current = rhs.m_field;
    while (current != nullptr && rhs_current != nullptr) {
        if (current->tp.x != rhs_current->tp.x || 
            current->tp.y != rhs_current->tp.y || 
            current->tp.p != rhs_current->tp.p) {
            return false;
        }
        current = current->next;
        rhs_current = rhs_current->next;
    }
    return current == nullptr && rhs_current == nullptr;
}

bool tetris::operator!=(tetris const& rhs) const {
    if (m_score != rhs.m_score || m_width != rhs.m_width || m_height != rhs.m_height) return true;
    node* current = m_field;
    node* rhs_current = rhs.m_field;
    while (current != nullptr && rhs_current != nullptr) {
        if (current->tp.x != rhs_current->tp.x || 
            current->tp.y != rhs_current->tp.y || 
            current->tp.p != rhs_current->tp.p) {
            return true;
        }
        current = current->next;
        rhs_current = rhs_current->next;
    }
    return current != rhs_current;
}

uint32_t tetris::score() const { return m_score; }

uint32_t tetris::width() const { return m_width; }

uint32_t tetris::height() const { return m_height; }

bool tetris::containment(piece const& p, int x, int y) const {
    for(uint32_t i = 0; i < p.side(); i++){
        for(uint32_t j = 0; j < p.side(); j++){
            if (p(i, j)) {
                int m_field_x = int(j) + x;
                int m_field_y = int(i) + y - int(p.side()) + 1;
                if (m_field_x < 0 || m_field_y < 0 || m_field_x >= int(m_width) || m_field_y >= int(m_height)) {
                    return false;
                }
                node* current = m_field;
                while (current) {
                    if(current->tp.p == p){
                        current = current->next;
                        continue;
                    }
                    int x_offset = current->tp.x;
                    int y_offset = current->tp.y;
                    piece const& fp = current->tp.p;
                    int r = m_field_y - y_offset+int(fp.side())-1;
                    int c = m_field_x - x_offset;
                    if(r < 0 || c < 0 || r >= int(fp.side()) || c >= int(fp.side())){
                        current = current->next;
                        continue;
                    } else{
                        if(fp(uint32_t(r),uint32_t(c))) {
                            return false;
                        }
                    }
                    current = current->next;
                }
            }
        }
    }
    return true;
}

void tetris::add(piece const& p, int x, int y) {
    if (!containment(p, x, y)) throw tetris_exception{"out of bounds"};
    node* tmp = new node;
    tmp->tp = {p, x, y};
    if(m_field){
        tmp->next = m_field;
        m_field = tmp;        
    } else{
        m_field = tmp;
        m_field->next = nullptr;
    }
}

void tetris::insert(piece const& p, int x){
    for(int i = int(p.side()+m_height); i >= 0; i--){
        if(containment(p,x,i)){
            add(p,x,i);
            std::vector<int> v(m_height, 0);
            for (node* current = m_field; current != nullptr; current = current->next) {
                //int x_offset = current->tp.x;
                int y_offset = current->tp.y;
                piece& fp = current->tp.p;
                for (int r = 0; r < int(fp.side()); r++) {
                    for (int c = 0; c < int(fp.side()); c++) {
                        if (fp(uint32_t(r), uint32_t(c))) {
                            int row = r + y_offset - int(fp.side()) + 1;
                            if (row >= 0 && row < int(m_height)) {
                                v[size_t(row)]++;
                            }
                        }
                    }
                }
            }
            for(int r = 0; r < int(m_height); r++){
                if(v[size_t(r)] == int(m_width)){
                    m_score+=m_width;
                    for (node* current = m_field; current != nullptr;){
                        piece& fp = current->tp.p;
                        int piece_row = r - current->tp.y+int(fp.side())-1;
                        if(piece_row >= 0 && piece_row < int(fp.side())) {
                            fp.cut_row(uint32_t(piece_row));
                        }
                        current = current->next;
                      }
                }
            }
            node* prev = nullptr;
            node* current = m_field;
            while (current) {
                piece& fp = current->tp.p;
                if (fp.empty()) {
                    if (prev) {
                        prev->next = current->next;
                        delete current;
                        current = prev->next;
                    } else {
                        m_field = current->next;
                        delete current;
                        current = m_field;
                    }
                }
                else {
                    prev = current;
                    current = current->next;
                }
            }
            bool b = true;
            while(b){
                b = false;
                for (node* current2 = m_field; current2 != nullptr;){
                    piece curr = current2->tp.p;
                    if(containment(curr,current2->tp.x,current2->tp.y+1)){
                        current2->tp.y++;
                        b = true;
                    }
                    current2 = current2->next;
                }
            }
            return;
        }
    }
    throw tetris_exception{"GAME OVER"};
}

// Iterator methods
tetris::iterator::iterator(node* ptr) : m_ptr(ptr) {}

tetris_piece& tetris::iterator::operator*() {
    return m_ptr->tp;
}

tetris_piece* tetris::iterator::operator->() {
    return &(m_ptr->tp);
}

tetris::iterator& tetris::iterator::operator++() {
    m_ptr = m_ptr->next;
    return *this;
}

tetris::iterator tetris::iterator::operator++(int /*dummy*/) {
    iterator tmp = *this;
    ++(*this);
    return tmp;
}

bool tetris::iterator::operator==(iterator const& rhs) const {
    return m_ptr == rhs.m_ptr;
}

bool tetris::iterator::operator!=(iterator const& rhs) const {
    return !(*this == rhs);
}

// Const iterator methods
tetris::const_iterator::const_iterator(node const* ptr) : m_ptr(ptr) {}

const tetris_piece& tetris::const_iterator::operator*() const {
    return m_ptr->tp;
}

const tetris_piece* tetris::const_iterator::operator->() const {
    return &(m_ptr->tp);
}

tetris::const_iterator& tetris::const_iterator::operator++() {
    m_ptr = m_ptr->next;
    return *this;
}

tetris::const_iterator tetris::const_iterator::operator++(int /*dummy*/) {
    const_iterator tmp = *this;
    ++(*this);
    return tmp;
}

bool tetris::const_iterator::operator==(const_iterator const& rhs) const {
    return m_ptr == rhs.m_ptr;
}

bool tetris::const_iterator::operator!=(const_iterator const& rhs) const {
    return !(*this == rhs);
}

// Begin/end methods for tetris class
tetris::iterator tetris::begin() {
    return iterator(m_field);
}

tetris::iterator tetris::end() {
    return iterator(nullptr);
}

tetris::const_iterator tetris::begin() const {
    return const_iterator(m_field);
}

tetris::const_iterator tetris::end() const {
    return const_iterator(nullptr);
}

std::ostream& operator<<(std::ostream& os, tetris const& t) {
    os << t.score() << ' ' << t.width() << ' ' << t.height() << '\n';
    for (tetris::const_iterator it = t.begin(); it != t.end(); ++it) {
        os << (*it).p << ' ' << (*it).x << ' ' << (*it).y << '\n';
    }
    return os;
}

void r(std::string& s){
    unsigned long l = 0, r = s.size()-1;
    while(l < r){
        char tmp = s[size_t(l)];
        s[size_t(l)] = s[size_t(r)];
        s[size_t(r)] = tmp;
        l++; r--;
    }
    return;
}

std::istream& operator>>(std::istream& is, tetris& t) {
    int score, width, height;
    std::string s;
    if(!(is >> std::ws >> score >> std::ws >> width >> std::ws >> height >> std::ws)) throw tetris_exception{"wrong input"};
    if(score < 0 || width < 0 || height < 0) throw tetris_exception{"wrong input"};
    t = tetris(uint32_t(width), uint32_t(height), uint32_t(score));
    while (true) {
        getline(is,s);
        if(s.size() == 0) break;
        r(s);
        is.putback('\n');
        for (char c : s) {
            is.putback(c);
        }

        bool b = false;
        for(char c : s){
            if (c == '(' || c == '[') {
                b = true;
                break;
            }
        }
        if(b == false){
            break;
        }        
        piece p;
        int x, y;
        if(!(is >> p >> x >> y >> std::ws)) throw tetris_exception{"wrong input"};
        t.add(p, x, y);
        if(is.eof()) break;
    }
    return is;
}

void tetris::print_ascii_art(std::ostream& os) const {
    std::vector<std::vector<int>> m_field_rep(m_height, std::vector<int>(m_width, 0));
    for (node* current = m_field; current != nullptr; current = current->next) {
        int x_offset = current->tp.x;
        int y_offset = current->tp.y;
        piece const& fp = current->tp.p;

        for (int r = 0; r < int(fp.side()); r++) {
            for (int c = 0; c < int(fp.side()); c++) {
                if (fp(uint32_t(r), uint32_t(c))) {
                    int row = r + y_offset - int(fp.side())+1;
                    int col = c + x_offset;
                    if (row >= 0 && row < int(m_height) && col >= 0 && col < int(m_width)) {
                        m_field_rep[size_t(row)][size_t(col)] = fp.color();
                    }
                }
            }
        }
    }
    for (uint32_t r = 0; r < m_height; r++) {
        os << "|";
        for (uint32_t c = 0; c < m_width; ++c) {
            int m_color = m_field_rep[r][c];
            if (m_color == 0) {
                os << ' ';
            } else {
                os << "\033[48;5;" << m_color << "m" << ' ' << "\033[m";
            }
        }
        os << "|" << "\n";
    }
    for(uint32_t c = 0; c < m_width; ++c) os << "-";
    os << "--" << " SCORE: " << m_score << "\n";
}