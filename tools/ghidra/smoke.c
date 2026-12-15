int swf_pose_scale(int n) { return (n * 41 + 50) / 100; }
int main(void) { return swf_pose_scale(100) != 41; }
