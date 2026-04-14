import java.util.*;

class Solution {
    public long minimumTotalDistance(List<Integer> robot, int[][] factory) {
        Collections.sort(robot);
        Arrays.sort(factory, (a, b) -> a[0] - b[0]);
        
        // Flatten factories into individual slots
        List<Integer> slots = new ArrayList<>();
        for (int[] f : factory) {
            for (int i = 0; i < f[1]; i++) {
                slots.add(f[0]);
            }
        }
        
        int n = robot.size();
        int m = slots.size();
        long INF = Long.MAX_VALUE / 2;
        
        // dp[i][j] = min cost assigning first i robots to first j slots
        long[][] dp = new long[n + 1][m + 1];
        
        // Fill with INF
        for (long[] row : dp) Arrays.fill(row, INF);
        
        // 0 robots = 0 cost regardless of slots
        for (int j = 0; j <= m; j++) dp[0][j] = 0;
        
        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= m; j++) {
                // Choice 1: skip slot j, don't assign robot i to it
                dp[i][j] = dp[i][j - 1];
                
                // Choice 2: assign robots [k..i] to slots [j-(i-k)..j] consecutively
                long cost = 0;
                for (int k = i; k >= 1; k--) {
                    // robot[k-1] → slot[j-(i-k+1)]
                    int slotIdx = j - (i - k + 1);
                    if (slotIdx < 0) break;
                    
                    cost += Math.abs(robot.get(k - 1) - slots.get(slotIdx));
                    
                    long prev = dp[k - 1][slotIdx];
                    if (prev < INF) {
                        dp[i][j] = Math.min(dp[i][j], prev + cost);
                    }
                }
            }
        }
        
        return dp[n][m];
    }
}
