class Solution {
    public int[] sortedSquares(int[] nums) {
        //int i=0;
        int a;
        int b[]=new int [nums.length];

       // int j=nums.length-1;

        for(int i=0;i<nums.length;i++){
            a=nums[i]*nums[i];
            b[i]=a;
        }

        Arrays.sort(b);
        return b;
        
        
        
    }
}
