class Solution {
    public int minOperations(int[] nums, int k) {
        int a=0;
        for(int i=0; i<nums.length;i++){
            a= a+ nums[i];
             }
        return a%k;
        
    }

}
