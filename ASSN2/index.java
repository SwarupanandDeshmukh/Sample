
import java.util.*;

class Node
{
    int[][] state;
    int g,h;
    int x,y;
    Node parent;
    
    Node(int[][] state, int g, int x, int y, Node parent, int[][] goal)
    {
        this.state = state;
        this.g = g;
        this.x = x;
        this.y = y;
        this.parent = parent;
        this.h = hamming(state, goal);
    }
    
    int f()
    {
        return g+h;
    }
    
    static int hamming(int[][] start, int[][] goal)
    {
        int mis = 0;
        for(int i = 0; i<3; i++)
        {
            for(int j =0; j<3; j++)
            {
                if(start[i][j] != 0 && start[i][j] != goal[i][j])
                    mis++;
            }
        }
        
        return mis;
    }
    
    
    String key()
    {
        StringBuilder sb = new StringBuilder();
        for(int[] row: state)
        {
            for(int v:row)
                sb.append(v).append(",");
        }
        
        return sb.toString();
        
    }
}


public class index
{
    static int[][] goal;
   static int[] dx = {-1, 1, 0, 0};
   static int[] dy = {0, 0, -1, 1};
    
    static boolean valid(int x, int y)
    {
        return x>= 0 && y>= 0 && x<3 && y<3;
    }
    
    static void printState(int[][] state)
    {
        for(int[] row: state)
        {
            for(int v:row)
            {
                System.out.print(v == 0 ? "_ " : v + " ");
            }
            System.out.println();
        }
        
        System.out.println();
    }
    
    
    static int countInversions(int[][] state)
    {
        int k = 0;
        int[] arr = new int[9];
        
        for(int i = 0; i<3; i++)
        {
            for(int j = 0; j<3; j++)
            {
                arr[k++] = state[i][j];
            }
        }
        
        int inv = 0;
        for(int i = 0; i<9; i++)
        {
            for(int j = i+1; j<9; j++)
            {
                if(arr[i] != 0 && arr[j] != 0 && arr[i] > arr[j])
                    inv++;
            }
        }
        
        return inv;
    }
    
    static boolean isSolvable(int[][] start, int[][] goal)
    {
        int sinv = countInversions(start);
        int ginv = countInversions(goal);
        
        return (sinv % 2) == (ginv % 2);
    }
    
    
    static void solve(int[][] start, int zx, int zy)
    {
        PriorityQueue<Node> pq = new PriorityQueue<>(Comparator.comparingInt(Node::f));
        Set<String> visited = new HashSet<>();
        
        Node StartNode = new Node(start, 0, zx,zy, null, goal);
        pq.add(StartNode);
        
        while(!pq.isEmpty())
        {
            Node curr = pq.poll();
            
            if(curr.h == 0)
            {
                System.out.println("\nGOAL REACHED !!");
                System.out.println("TOTAL MOVES : " + curr.g);
                System.out.println("\n SOLUTION PATH \n");
                
                List<Node> path = new ArrayList<>();
                while(curr != null)
                {
                    path.add(curr);
                    curr = curr.parent;
                }
                
                Collections.reverse(path);
                
                for(Node n : path)
                {
                    printState(n.state);
                    System.out.println("F(n) value : " + n.f());
                }
                
                return;
            }
            
            visited.add(curr.key());
            
            for(int i = 0; i<4; i++)
            {
                int nx = curr.x + dx[i];
                int ny = curr.y + dy[i];
                
                if(valid(nx,ny))
                {
                    int[][] newstate = new int[3][3];
                    for(int r = 0; r<3; r++)
                        newstate[r] = curr.state[r].clone();
                    
                    newstate[curr.x][curr.y] = newstate[nx][ny];
                    newstate[nx][ny] = 0;
                    
                    Node child = new Node(newstate, curr.g + 1, nx, ny,curr, goal);
                    
                    if(!visited.contains(child.key()))
                        pq.add(child);
                }
            }
        }
    }
    
    
    
    public static void main(String args[])
    {
        Scanner sc = new Scanner(System.in);
        int[][] start = new int[3][3];
        goal = new int[3][3];
        
        int zx = 0, zy = 0;
        
        System.out.println("Enter start state : ");
        for(int i = 0; i<3; i++)
        {
            for(int j = 0; j<3; j++)
            {
                start[i][j] = sc.nextInt();
                if(start[i][j] == 0)
                {
                     zx = i;
                     zy = j;
                }
                
            }
        }
        
        
        System.out.println("Enter goal state : ");
        for(int i = 0; i<3; i++)
        {
            for(int j = 0; j<3; j++)
            {
                goal[i][j] = sc.nextInt();
            }
        }
        
        if(!isSolvable(start, goal))
        {
            System.out.println("Not Solvable");
            return;
        }
        
        solve(start, zx, zy);
    }
}