/**
 * @file shortest-path-given-neighbor-dijkstra.cpp
 * @brief Find the shortest path for a given obstcle location.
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
        using pos = std::pair< int, int >;
        using state = std::pair< int, pos >;

        //  Make an obstacle table, O( N )
        std::vector< std::vector< bool > > is_obst( H, std::vector< bool >( W, false ) );
        for( int i = 0; i < M; i++ ) {
            is_obst.at( Obs_Pos.at( i ).first ).at( Obs_Pos.at( i ).second ) = true;
        }

        //  Main::Find a solution
        std::priority_queue< state, std::vector< state >, std::greater< state > > pq;
        std::vector< std::vector< int > > cost( H, std::vector< int >( W, INF ) );
        std::vector< std::vector< pos > > prev( H, std::vector< pos >( W, { INF, INF } ) );

        //  Find the shortest path by Dijkstra's algorithm, O( N log N )
        cost.at( S.first ).at( S.second ) = 0;
        pq.push( { 0, S } );
        while( !pq.empty( ) ) {
            auto s = pq.top( );
            auto [ c, p ] = s;
            pq.pop( );
            // if( p == G ) {
            //     break;
            // }
            if( c != cost.at( p.first ).at( p.second ) ) {
                continue;
            }
            for( const auto &c_d : Cost_Dij ) {
                const auto &[ c2, d ] = c_d;
                auto q = p + d;
                if( is_in_range( q, { 0, 0 }, { H, W } ) and !is_obst.at( q.first ).at( q.second ) and
                    c + c2 < cost.at( q.first ).at( q.second ) ) {
                    cost.at( q.first ).at( q.second ) = c + c2;
                    prev.at( q.first ).at( q.second ) = p;
                    pq.push( { c + c2, q } );
                }
            }
        }

        //  Fina a path by back-tracking
        //  If a goal has not been visited, early return
        std::vector< pos > path;
        if( cost.at( G.first ).at( G.second ) == INF ) {
            return std::pair< int, std::vector< pos > >{ cost.at( G.first ).at( G.second ), path };
        }

        //  If a goal has been visited, retrieve a path, O( N )
        auto p = G;
        path.push_back( p );
        while( prev.at( p.first ).at( p.second ) != pos{ INF, INF } ) {
            p = prev.at( p.first ).at( p.second );
            path.push_back( p );
        }
        std::reverse( path.begin( ), path.end( ) );

        //  Retrun a cost and path
        return std::pair< int, std::vector< pos > >{ cost.at( G.first ).at( G.second ), path };
    };

    //  Main::Find a solution
    auto answer = solve( );

    //  Main::Output a solution
    std::cout << answer << std::endl;

    //  Finalize
    return 0;
}
