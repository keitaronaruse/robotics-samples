/**
 * @file max-cum-clear-min-length-path-given-neighbor-dijkstra.cpp
 * @brief Find the cumulative maximum clearance path for a given obstcle location.
 * @author Keitaro Naruse
 * @date 2026-12-01, 2026-12-06
 * @copyright MIT License
 * @details nighbor of eight, by Dijkstra's algorothm, implemented by proprotiy_queue
 * @note Memory: O( N ), Time: O( N log N ), N = H W, H, W = 10^3
 */
#include <iostream>
#include <iomanip>
#include <string>
#include <algorithm>
#include <vector>
#include <list>
#include <map>
#include <set>
#include <queue>
#include <stack>
#include <deque>
#include <iterator>
#include <cmath>
#include <numeric>
#include <tuple>
#include <cassert>

//  Prototypes of my functions
//  std::pair
template < class A, class B >
std::ostream &operator<<( std::ostream &os, const std::pair< A, B > &p );
template < class A, class B >
std::istream &operator>>( std::istream &is, std::pair< A, B > &p );
template < class A, class B >
std::pair< A, B > operator+( const std::pair< A, B > &a, const std::pair< A, B > &b );
template < class A, class B >
std::pair< A, B > operator-( const std::pair< A, B > &a, const std::pair< A, B > &b );
template < class A, class B >
std::pair< A, B > &operator+=( std::pair< A, B > &a, const std::pair< A, B > &b );
template < class A, class B >
std::pair< A, B > &operator-=( std::pair< A, B > &a, const std::pair< A, B > &b );

//  operator << and operator >>
template < class A, class B, class C >
std::ostream &operator<<( std::ostream &os, const std::tuple< A, B, C > &t );
template < class A, class B, class C >
std::istream &operator>>( std::istream &is, std::tuple< A, B, C > &t );
template < class T >
std::ostream &operator<<( std::ostream &os, const std::vector< T > &c );
template < class T >
std::ostream &operator<<( std::ostream &os, const std::list< T > &c );
template < class T >
std::ostream &operator<<( std::ostream &os, const std::set< T > &c );
template < class T >
std::ostream &operator<<( std::ostream &os, const std::multiset< T > &c );
template < class T >
std::ostream &operator<<( std::ostream &os, const std::vector< std::vector< T > > &cc );
template < class T >
std::ostream &operator<<( std::ostream &os, const std::deque< T > &c );
template < class A, class B >
std::ostream &operator<<( std::ostream &os, const std::map< A, B > &c );
template < class T >
std::ostream &operator<<( std::ostream &os, const std::queue< T > &c );
template < class T, class C >
std::ostream &operator<<( std::ostream &os, const std::priority_queue< T, std::vector< T >, C > &c );

//  Reference functions
template < class T >
T &ref( std::vector< std::vector< T > > &cc, const std::pair< int, int > &p );
template < class T >
const T &ref( const std::vector< std::vector< T > > &cc, const std::pair< int, int > &p );
std::string::value_type &ref( std::vector< std::string > &cc, const std::pair< int, int > &p );
const std::string::value_type &ref( const std::vector< std::string > &cc, const std::pair< int, int > &p );

//  2D grid relates
template < class A, class B >
bool is_in_range( const std::pair< A, B > &p, const std::pair< A, B > &down_left, const std::pair< A, B > &up_right );

//  Output functions
template < class T >
std::ostream &println( std::ostream &os, const std::vector< T > &v );

//  Implementation of my functions
template < class A, class B >
std::ostream &operator<<( std::ostream &os, const std::pair< A, B > &p ) {
    os << "( " << p.first << ", " << p.second << " )";
    // os << p.first << " " << p.second;
    return os;
}

template < class A, class B >
std::istream &operator>>( std::istream &is, std::pair< A, B > &p ) {
    is >> p.first >> p.second;
    return is;
}

template < class A, class B >
std::pair< A, B > operator+( const std::pair< A, B > &a, const std::pair< A, B > &b ) {
    return std::pair< A, B >( a.first + b.first, a.second + b.second );
}

template < class A, class B >
std::pair< A, B > operator-( const std::pair< A, B > &a, const std::pair< A, B > &b ) {
    return std::pair< A, B >( a.first - b.first, a.second - b.second );
}

template < class A, class B >
std::pair< A, B > &operator+=( std::pair< A, B > &a, const std::pair< A, B > &b ) {
    a.first += b.first;
    a.second += b.second;
    return a;
}

template < class A, class B >
std::pair< A, B > &operator-=( std::pair< A, B > &a, const std::pair< A, B > &b ) {
    a.first -= b.first;
    a.second -= b.second;
    return a;
}

template < class A, class B, class C >
std::ostream &operator<<( std::ostream &os, const std::tuple< A, B, C > &t ) {
    const auto &[ a, b, c ] = t;
    os << "( " << a << ", " << b << ", " << c << " )";
    // os << a << " " << b << " " << c <<;
    return os;
}

template < class A, class B, class C >
std::istream &operator>>( std::istream &is, std::tuple< A, B, C > &t ) {
    auto &[ a, b, c ] = t;
    is >> a >> b >> c;
    return is;
}

template < class T >
std::ostream &operator<<( std::ostream &os, const std::vector< T > &c ) {
    for( auto it = c.begin( ); it != c.end( ); it++ ) {
        os << *it << ( it == --c.end( ) ? "" : " " );
    }
    return os;
}

template < class T >
std::ostream &operator<<( std::ostream &os, const std::list< T > &c ) {
    for( auto it = c.begin( ); it != c.end( ); it++ ) {
        os << *it << ( it == --c.end( ) ? "" : " " );
    }
    return os;
}

template < class T >
std::ostream &operator<<( std::ostream &os, const std::set< T > &c ) {
    for( auto it = c.begin( ); it != c.end( ); it++ ) {
        os << *it << ( it == --c.end( ) ? "" : " " );
    }
    return os;
}

template < class T >
std::ostream &operator<<( std::ostream &os, const std::multiset< T > &c ) {
    for( auto it = c.begin( ); it != c.end( ); it++ ) {
        os << *it << ( it == --c.end( ) ? "" : " " );
    }
    return os;
}

template < class T >
std::ostream &operator<<( std::ostream &os, const std::vector< std::vector< T > > &cc ) {
    for( auto it = cc.begin( ); it != cc.end( ); it++ ) {
        os << *it;
        if( it != --cc.end( ) ) {
            os << std::endl;
        }
    }
    return os;
}

template < class T >
std::ostream &operator<<( std::ostream &os, const std::deque< T > &c ) {
    for( auto it = c.begin( ); it != c.end( ); it++ ) {
        os << *it << ( it == --c.end( ) ? "" : " " );
    }
    return os;
}

template < class A, class B >
std::ostream &operator<<( std::ostream &os, const std::map< A, B > &c ) {
    for( auto it = c.begin( ); it != c.end( ); it++ ) {
        os << *it << ( it == --c.end( ) ? "" : " " );
    }
    return os;
}

template < class T >
std::ostream &operator<<( std::ostream &os, const std::queue< T > &c ) {
    std::queue< T > q = c;
    while( !q.empty( ) ) {
        os << q.front( ) << " ";
        q.pop( );
    }
    return os;
}

template < class T, class C >
std::ostream &operator<<( std::ostream &os, const std::priority_queue< T, std::vector< T >, C > &c ) {
    auto pq = c;
    while( !pq.empty( ) ) {
        os << pq.top( ) << " ";
        pq.pop( );
    }
    return os;
}

//  2D grid relates
template < class A, class B >
bool is_in_range( const std::pair< A, B > &p, const std::pair< A, B > &down_left, const std::pair< A, B > &up_right ) {
    auto [ i, j ] = p;
    auto [ d, l ] = down_left;
    auto [ u, r ] = up_right;
    if( d <= i && i < u && l <= j & j < r ) {
        return true;
    }
    return false;
}

//  Print functions
template < class T >
std::ostream &println( std::ostream &os, const std::vector< T > &v ) {
    for( const auto &e : v ) {
        os << e << std::endl;
    }
    return os;
}

//  Constants
const int INF = 1 << 30;

int main( ) {
    //  Read K, 1 <= K
    int K;
    std::cin >> K;
    //  Read { C_i, { Vi, Ui } }, 1 <= Ci <= 10^3, Vi, Ui = { -1, 0, 1 }
    std::vector< std::pair< int, std::pair< int, int > > > Cost_Dij( K );
    for( int k = 0; k < K; k++ ) {
        std::cin >> Cost_Dij.at( k );
    }

    //  Read H, W, 1 <= H, W <= 10^3
    int H, W;
    std::cin >> H >> W;
    //  Read S, G;
    std::pair< int, int > S, G;
    std::cin >> S >> G;
    //  Read M,  0 <= M <= 10^6
    int M;
    std::cin >> M;
    std::vector< std::pair< int, int > > Obs_Pos( M );
    for( int i = 0; i < M; i++ ) {
        std::cin >> Obs_Pos.at( i );
    }

    //  Main::Solve
    auto solve = [ & ]( ) {
        //  Main::Preprocess
        //  pos = { v, u }
        using pos = std::pair< int, int >;
        //  cost = { cumulative clearance (negative), positive path length }
        using cost = std::pair< int, int >;
        //  state = { cost, pos }
        using state = std::pair< cost, pos >;

        //  Make a clearance table, O( N )
        std::vector< std::vector< int > > clear( H, std::vector< int >( W, -INF ) );
        std::queue< std::pair< int, int > > que;
        for( int i = 0; i < M; i++ ) {
            clear.at( Obs_Pos.at( i ).first ).at( Obs_Pos.at( i ).second ) = 0;
            que.push( Obs_Pos.at( i ) );
        }
        while( !que.empty( ) ) {
            auto p = que.front( );
            que.pop( );
            for( const auto &cd : Cost_Dij ) {
                auto [ c, d ] = cd;
                auto q = p + d;
                if( is_in_range( q, { 0, 0 }, { H, W } ) and clear.at( q.first ).at( q.second ) == -INF ) {
                    clear.at( q.first ).at( q.second ) = clear.at( p.first ).at( p.second ) - 1;
                    que.push( q );
                }
            }
        }
        // std::cerr << clear << std::endl;

        //  Main::Find a solution
        std::priority_queue< state, std::vector< state >, std::greater< state > > pq;
        std::vector< std::vector< cost > > cost_table( H, std::vector< cost >( W, { INF, INF } ) );
        std::vector< std::vector< pos > > prev( H, std::vector< pos >( W, { INF, INF } ) );

        //  Find maximum cumulative clearance, O( N log N )
        cost_table.at( S.first ).at( S.second ) = { clear.at( S.first ).at( S.second ), 0 };
        pq.push( { cost_table.at( S.first ).at( S.second ), S } );
        while( !pq.empty( ) ) {
            auto s = pq.top( );
            auto [ c, p ] = s;
            pq.pop( );
            // if( p == G ) {
            //     break;
            // }
            if( c != cost_table.at( p.first ).at( p.second ) ) {
                continue;
            }
            for( const auto &c_d : Cost_Dij ) {
                const auto &[ c_len, d ] = c_d;
                auto q = p + d;
                if( is_in_range( q, { 0, 0 }, { H, W } ) and clear.at( q.first ).at( q.second ) != 0 ) {
                    auto c_new = std::pair< int, int >{ std::max( c.first, clear.at( q.first ).at( q.second ) ),
                                                        c.second + c_len };
                    if( c_new < cost_table.at( q.first ).at( q.second ) ) {
                        cost_table.at( q.first ).at( q.second ) = c_new;
                        prev.at( q.first ).at( q.second ) = p;
                        pq.push( { c_new, q } );
                    }
                }
            }
        }

        //  Find a path by back-tracking
        std::vector< pos > path;
        //  If a goal has not been visited, early return with an empty path
        if( cost_table.at( G.first ).at( G.second ) == cost{ INF, INF } ) {
            return std::pair< cost, std::vector< pos > >{ cost_table.at( G.first ).at( G.second ), path };
        }

        //  If a goal has been visited, retrieve a path
        auto p = G;
        path.push_back( p );
        while( prev.at( p.first ).at( p.second ) != pos{ INF, INF } ) {
            p = prev.at( p.first ).at( p.second );
            path.push_back( p );
        }
        std::reverse( path.begin( ), path.end( ) );

        return std::pair< cost, std::vector< pos > >{ cost_table.at( G.first ).at( G.second ), path };
    };

    //  Main::Find a solution
    auto answer = solve( );

    //  Main::Output a solution
    std::cout << answer << std::endl;

    //  Finalize
    return 0;
}
