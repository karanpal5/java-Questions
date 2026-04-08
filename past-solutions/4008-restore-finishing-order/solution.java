import java.util.*;

class Solution {
    public int[] recoverOrder(int[] order, int[] friends) {
        Set<Integer> set = new HashSet<>();
        
        for (int f : friends) {
            set.add(f);
        }
        
        List<Integer> result = new ArrayList<>();
        
        for (int o : order) {
            if (set.contains(o)) {
                result.add(o);
            }
        }
        
        int[] ans = new int[result.size()];
        for (int i = 0; i < result.size(); i++) {
            ans[i] = result.get(i);
        }
        
        return ans;
    }
}
