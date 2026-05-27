#include <gtest/gtest.h>

#include "graph.h"

TEST(StudentTest, EdgesFromSmall) {
  Graph G;
  file_to_graph("../src/small.txt", G);
  VertexList n = G.edges_from(1);
  EXPECT_EQ(n.size(), 2);
  EXPECT_EQ(n[0], 0);
  EXPECT_EQ(n[1], 2);
}

TEST(StudentTest, FindSetPathCompression) {
  DisjointSet ds(5);
  for (int i = 0; i < 5; i++) ds.makeSet(i);
  ds.unionSets(0, 1);
  ds.unionSets(1, 2);
  ds.unionSets(2, 3);
  Vertex root = ds.findSet(0);
  EXPECT_EQ(ds.findSet(1), root);
  EXPECT_EQ(ds.findSet(2), root);
  EXPECT_EQ(ds.findSet(3), root);
  EXPECT_NE(ds.findSet(4), root);
}

TEST(StudentTest, DFSMedium) {
  Graph G;
  file_to_graph("../src/medium.txt", G);
  VertexList result = dfs(G, 0);
  VertexList expected = {0, 5, 2, 3, 4, 1};
  EXPECT_EQ(result, expected);
}

TEST(StudentTest, BFSMedium) {
  Graph G;
  file_to_graph("../src/medium.txt", G);
  VertexList result = bfs(G, 0);
  VertexList expected = {0, 1, 5, 2, 4, 3};
  EXPECT_EQ(result, expected);
}

TEST(StudentTest, KruskalsMediumWeight) {
  Graph G;
  file_to_graph("../src/medium.txt", G);
  EdgeList mst = Kruskals(G);
  EXPECT_EQ(sum_weights(mst), 11);
  EXPECT_EQ(mst.size(), 5);
}
