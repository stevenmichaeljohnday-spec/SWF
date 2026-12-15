import unittest
from rage_vdp_groups import groups

class TestSpatialGrouping(unittest.TestCase):
    def item(self,i,x,y):
        return {"index":i,"x":x,"y":y,"width_tiles":1,"height_tiles":1}
    def test_parts_group_and_separate_character(self):
        result=groups([self.item(0,0,0),self.item(1,16,4),self.item(2,110,40)],8)
        self.assertEqual([[s["index"] for s in g] for g in result],[[0,1],[2]])
    def test_zero_gap_does_not_join_distant_parts(self):
        self.assertEqual(len(groups([self.item(0,0,0),self.item(1,16,4)],0)),2)
    def test_transitive_chaining(self):
        self.assertEqual(len(groups([self.item(0,0,0),self.item(1,15,0),self.item(2,30,0)],7)),1)
if __name__=="__main__":unittest.main()
