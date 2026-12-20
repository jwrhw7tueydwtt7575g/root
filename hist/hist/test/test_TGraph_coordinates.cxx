#include "TGraph.h"
#include "gtest/gtest.h"

#include <stdexcept>
#include <vector>

TEST(TGraphCoordinates, CopiesCoordinates)
{
   std::vector<double> x{1., 2.};
   const double y[] = {3., 4.};
   TGraph graph(x, y);
   x[0] = 0.;
   ASSERT_EQ(graph.GetN(), 2);
   EXPECT_DOUBLE_EQ(graph.GetPointX(0), 1.);
   EXPECT_DOUBLE_EQ(graph.GetPointY(1), 4.);
}

TEST(TGraphCoordinates, InitializerLists)
{
   TGraph graph({1., 2., 3.}, {4., 5., 6.});
   ASSERT_EQ(graph.GetN(), 3);
   EXPECT_DOUBLE_EQ(graph.GetPointX(2), 3.);
   EXPECT_DOUBLE_EQ(graph.GetPointY(0), 4.);
   EXPECT_EQ(TGraph({}, {}).GetN(), 0);
   EXPECT_THROW(TGraph({1., 2.}, {3.}), std::invalid_argument);
   EXPECT_THROW(TGraph({1.}, {2., 3.}), std::invalid_argument);
}
