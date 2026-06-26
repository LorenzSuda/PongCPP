#include "utility/FVector2.h"
#include "raymath.h"
#include <cmath>

//il dot prod serve a calcolare l'angolo tra due vettori, se è 0 sono perpendicolari, se è positivo sono nello stesso verso, se è negativo sono in direzioni opposte
float FVector2::Dot(const FVector2& other) const
{
    return x*other.x + y*other.y; 
}

FVector2 FVector2::Nomalized() const
{
    return {Vector2Normalize(*this)};
}

float FVector2::SqrDistance(const FVector2& A, const FVector2& B)
{
    float dx = A.x - B.x;
    float dy = A.y - B.y;
    return dx*dx + dy*dy;
}
float FVector2::Distance(const FVector2& A, const FVector2& B){
    return std::sqrt(SqrDistance(A,B));
}

float FVector2::Magnitude()
{
   return Vector2Length({x,y});
}